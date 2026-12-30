#include "mixer.h"

#include <stdint.h>
#include <stdlib.h>

void *mixerCreate(float sampleRate)
{
    (void)sampleRate;

    mixer_t *mixer = calloc(1, sizeof(*mixer));
    if (mixer == NULL) {
        return NULL;
    }

    mixer->master = 1.0f;
    return mixer;
}

void mixerDestroy(void *state)
{
    mixer_t *mixer = state;

    if (mixer == NULL) {
        return;
    }

    free(mixer->gains);
    free(mixer);
}

void mixerSetMaster(mixer_t *mixer, float master)
{
    mixer->master = master;
}

bool mixerAddInput(mixer_t *mixer, float gain)
{
    if (mixer->count == mixer->capacity) {
        size_t newCapacity;

        if (mixer->capacity == 0) {
            newCapacity = 4;
        } else {
            if (mixer->capacity > SIZE_MAX / 2) {
                return false;
            }

            newCapacity = mixer->capacity * 2;
        }

        if (newCapacity > SIZE_MAX / sizeof(*mixer->gains)) {
            return false;
        }

        float *newGains = realloc(
            mixer->gains,
            newCapacity * sizeof(*newGains)
        );

        if (newGains == NULL) {
            return false;
        }

        mixer->gains = newGains;
        mixer->capacity = newCapacity;
    }

    mixer->gains[mixer->count] = gain;
    mixer->count++;

    return true;
}

bool mixerRemoveInput(mixer_t *mixer, size_t index)
{
    if (index >= mixer->count) {
        return false;
    }

    for (size_t i = index; i < mixer->count - 1; i++) {
        mixer->gains[i] = mixer->gains[i + 1];
    }

    mixer->count--;

    return true;
}

void mixerProcess(void *state, const processContext_t *context)
{
    mixer_t *mixer = state;

    if (context->outputCount == 0) {
        return;
    }

    float *output = context->outputs[0];

    // The graph should guarantee that input and gain counts match.
    if (context->inputCount != mixer->count) {
        for (size_t i = 0; i < context->frameCount; i++) {
            output[i] = 0.0f;
        }
        return;
    }

    for (size_t i = 0; i < context->frameCount; i++) {
        float sample = 0.0f;

        for (size_t j = 0; j < context->inputCount; j++) {
            sample += context->inputs[j][i] * mixer->gains[j];
        }

        output[i] = sample * mixer->master;
    }
}
