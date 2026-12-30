#pragma once

#include <stdlib.h>
#include "stdbool.h"
#include "synth.h"

typedef struct {
    float master;
    float *gains;
    size_t count;
    size_t capacity;
} mixer_t;

void *mixerCreate(float sampleRate);
void mixerDestroy(void *state);

void mixerSetMaster(mixer_t *mixer, float master);
bool mixerAddInput(mixer_t *mixer, float gain);
bool mixerRemoveInput(mixer_t *mixer, size_t index);

void mixerProcess(void *state, const processContext_t *context);
