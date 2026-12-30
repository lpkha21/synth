#pragma once
#include "stdlib.h"
#include "synth.h"

typedef enum {
  WAVE_SINE,
  WAVE_SQUARE,
  WAVE_SAW,
  WAVE_TRIANGLE,
} waveForm_e;

typedef struct {
  waveForm_e waveform;
  float frequency;
  float amplitude;
  float phase;
  float dutyCycle;
  float sampleRate;
  float phaseIncrement;
} oscillator_t;

void* oscillatorCreate(float sampleRate);
void oscillatorDestroy(void *state);
void oscillatorSetFrequency(oscillator_t *oscillator, float freq);
void oscillatorSetDuty(oscillator_t *oscillator, float duty);
void oscillatorSetAmplitude(oscillator_t *oscillator, float amp);
void oscillatorSetWaveform(oscillator_t *oscillator, waveForm_e waveform);
void oscillatorInit(oscillator_t *oscillator, waveForm_e waveForm, float sampleRate);
void oscillatorProcess(void *state, const processContext_t *context);
