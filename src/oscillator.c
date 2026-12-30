#include "oscillator.h"
#include <math.h>
#include <stdlib.h>

void* oscillatorCreate(float sampleRate)
{
  oscillator_t *oscillator = calloc(1, sizeof(oscillator_t));
  if (oscillator == NULL) {
    return NULL;
  }
  oscillator->sampleRate = sampleRate;
  oscillator->amplitude = 0.5f;
  oscillator->dutyCycle = 0.5f;
  oscillator->waveform = WAVE_SINE;

  return oscillator;
}

void oscillatorDestroy(void *state)
{
  free(state);
}

void oscillatorSetFrequency(oscillator_t *oscillator, float freq)
{
  oscillator->frequency = freq;
  oscillator->phaseIncrement = 2.0f * M_PI * oscillator->frequency / oscillator->sampleRate;
}

void oscillatorSetDuty(oscillator_t *oscillator, float duty)
{
  oscillator->dutyCycle = duty;
}

void oscillatorSetAmplitude(oscillator_t *oscillator, float amp)
{
  oscillator->amplitude = amp;
}

void oscillatorSetWaveform(oscillator_t *oscillator, waveForm_e waveform)
{
  oscillator->waveform = waveform;
}


static float oscillatorSine(const oscillator_t *oscillator)
{
  float out = oscillator->amplitude * sinf(oscillator->phase);
  return out;
}

static float oscillatorSquare(const oscillator_t *oscillator)
{
  float out = oscillator->phase < 2*M_PI*oscillator->dutyCycle ? oscillator->amplitude : -oscillator->amplitude; 
  
  return out;
}

static float oscillatorSaw(const oscillator_t *oscillator)
{
  float out = oscillator->amplitude * (oscillator->phase - M_PI) / M_PI;
  return out;
}

static float oscillatorTriangle(const oscillator_t *oscillator)
{
    float center = oscillator->dutyCycle * 2.0f * M_PI;
    float amplitude = oscillator->amplitude;
    float phase = oscillator->phase;
    float out;

    if (phase < center) {
        out = amplitude * (-1.0f + 2.0f * phase / center);
    } else {
        out = amplitude * (1.0f - 2.0f * (phase - center) / (2.0f * M_PI - center));
    }
    return out;
}


float oscillatorGenerateSample(oscillator_t *oscillator)
{
  float out = 0.0f;
  switch(oscillator->waveform){
    case WAVE_SINE:
      out = oscillatorSine(oscillator); 
      break;
    case WAVE_SQUARE:
      out = oscillatorSquare(oscillator); 
      break;
    case WAVE_SAW:
      out = oscillatorSaw(oscillator);
      break;
    case WAVE_TRIANGLE:
      out = oscillatorTriangle(oscillator);
      break;
    default:
      break;
  }
  oscillator->phase =  oscillator->phase + oscillator->phaseIncrement; 
  if (oscillator->phase >= 2.0 * M_PI) {
    oscillator->phase -= 2.0 * M_PI;
  }
  return out;
}

void oscillatorProcess(void *state, const processContext_t *context)
{
    oscillator_t *oscillator = state;

    float *output = context->outputs[0];

    for (size_t i = 0; i < context->frameCount; i++) {
        output[i] = oscillatorGenerateSample(oscillator);
    }
}
