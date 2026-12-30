#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>


typedef uint32_t moduleId_t; 

typedef enum {
  MODULE_OSCILLATOR,
  MODULE_FILTER,
  MODULE_MIXER
} moduleType_e;

typedef struct {
  moduleId_t id;
  moduleType_e type;
  void *state;
} module_t;

typedef struct {
  const float  *const *inputs;
  float *const *outputs;

  size_t inputCount;
  size_t outputCount;
  size_t frameCount;
} processContext_t;

typedef struct {
  void* (*create)  (float sampleRate);
  void  (*destroy) (void *state);
  void  (*process) (void *state, const processContext_t *context);
} moduleOps_t;

typedef struct {
  moduleId_t source;
  uint32_t sourcePort;

  moduleId_t destination;
  uint32_t destinationPort;
} connection_t;

typedef struct {
  module_t **modules;
  moduleId_t moduleCount;
  size_t capacity;
  moduleId_t nextId;
  connection_t *connections;
  size_t connectionCount;
  size_t connectionCap;
  float sampleRate;
} synth_t;

void synthInit(synth_t *synth, float sampleRate);
moduleId_t synthAddModule(synth_t *synth, moduleType_e type);
module_t *synthGetModule(synth_t *synth, moduleId_t id);
void synthRemoveModule(synth_t *synth, moduleId_t id);
void synthDestroy(synth_t *synth);
float synthGenerateSample(synth_t *synth);
bool synthConnect(synth_t *synth, moduleId_t source, uint32_t sourcePort,
    moduleId_t destination, uint32_t destinationPort);
bool synthDisconnect(synth_t *synth, moduleId_t source, uint32_t sourcePort,
    moduleId_t destination, uint32_t destinationPort);
