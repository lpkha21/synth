#pragma once
#include <stdlib.h>
#include "synth.h"

typedef enum {
  FILTER_LOWPASS,
  FILTER_HIGHPASS
} filterType_e;

typedef struct {
  filterType_e type;

  float cutoff;
  float sampleRate;

  float prevInput;
  float prevOut;

  float alpha;
} filter_t;


void* filterCreate(float sampleRate);
void filterDestroy(void *state);
void filterSetCutoff(filter_t *filter, float cutoff);
void filterSetType(filter_t *filter, filterType_e type);
void filterProcess(void *state, const processContext_t *context);
