#include "filter.h"
#include <math.h>
#include <stdlib.h>

void* filterCreate(float sampleRate)
{
  filter_t *filter = calloc(1, sizeof(filter_t));
  if (filter == NULL) {
    return NULL;
  }
  filter->sampleRate = sampleRate;
  filter->type = FILTER_LOWPASS;
  filterSetCutoff(filter, 1000.0f);
  return filter;
}

void filterDestroy(void *state)
{
  free(state);
}

void filterSetType(filter_t *filter, filterType_e type)
{
  filter->type = type;
  filterSetCutoff(filter, filter->cutoff);
}

void filterSetCutoff(filter_t *filter, float cutoff)
{
    filter->cutoff = cutoff;

    float exponential = expf(-2.0f * M_PI * cutoff / filter->sampleRate);

    if (filter->type == FILTER_LOWPASS) {
        filter->alpha = 1.0f - exponential;
    } else if (filter->type == FILTER_HIGHPASS) {
        filter->alpha = exponential;
    }
}

static float filterProcessSample(filter_t *filter, float input)
{
  float output = 0;
  switch (filter->type) {
    case FILTER_LOWPASS:
      filter->prevOut = filter->prevOut + filter->alpha * (input - filter->prevOut);
      filter->prevInput = input;
      output = filter->prevOut;
    break;

    case FILTER_HIGHPASS:
      filter->prevOut = filter->alpha * (filter->prevOut + input - filter->prevInput);
      filter->prevInput = input;
      output = filter->prevOut;
    break;

    default:
      output = 0;
  }
  return output;
}

void filterProcess(void *state, const processContext_t *context)
{
    filter_t *filter = state;

    const float *input = context->inputs[0];
    float *output = context->outputs[0];

    for (size_t i = 0; i < context->frameCount; i++) {
        output[i] = filterProcessSample(filter, input[i]);
    }
}
