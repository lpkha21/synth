#include "synth.h"
#include <stdlib.h>
#include <stdint.h>
#include "mixer.h"
#include "oscillator.h"
#include "filter.h"
#include "synth.h"

static const moduleOps_t moduleOps[] = {
  [MODULE_OSCILLATOR] = {
    .create  = oscillatorCreate,
    .destroy = oscillatorDestroy,
    .process = oscillatorProcess,
  },
  [MODULE_FILTER] = {
    .create  = filterCreate, 
    .destroy = filterDestroy,
    .process = filterProcess,   
  },
  [MODULE_MIXER] = {
    .create  = mixerCreate,
    .destroy = mixerDestroy,
    .process = mixerProcess,
  },
};


void synthInit(synth_t *synth, float sampleRate)
{
  synth->moduleCount = 0;
  synth->capacity = 0;
  synth->modules = NULL;
  synth->connectionCount = 0;
  synth->connectionCap = 0;
  synth->connections = NULL;
  synth->nextId = 0;
  synth->sampleRate = sampleRate;
}

moduleId_t synthAddModule(synth_t *synth, moduleType_e type)
{
  // realloc memory
  if (synth->moduleCount >= synth->capacity) {
    synth->capacity *= 2;
    module_t **newModules = realloc(synth->modules, 
        synth->capacity * sizeof(module_t*));
    if (newModules == NULL) {
      return UINT32_MAX;
    }
    synth->modules = newModules;
  }
  
  module_t *module = malloc(sizeof(module_t));
  if (module == NULL) {
    return UINT32_MAX;
  }
  void *state = moduleOps[type].create(synth->sampleRate);
  if (state == NULL) {
    free(module);
    return UINT32_MAX;
  }

  module->type = type;
  module->id = synth->nextId++;
  module->state = state; 
  synth->modules[synth->moduleCount++] = module;

  return module->id;
}

module_t *synthGetModule(synth_t *synth, moduleId_t id)
{
  for (size_t i = 0; i < synth->moduleCount; i++) {
    if (synth->modules[i]->id == id) {
      return synth->modules[i];
    }
  }

  return NULL;
}

void synthRemoveModule(synth_t *synth, moduleId_t id)
{
  for (size_t i = 0; i < synth->moduleCount; i++) {
    module_t *module = synth->modules[i];

    if (synth->modules[i]->id == id) {
      moduleOps[module->type].destroy(module->state); 
      free(module);
      synth->modules[i] = synth->modules[synth->moduleCount-1];
      synth->moduleCount--;

      break;
    }
  }

  for (size_t i = 0; i < synth->connectionCount;) {
    connection_t *connection = &synth->connections[i];

    if (connection->source == id || connection->destination == id) {
      synth->connections[i] = synth->connections[synth->connectionCount - 1];
      synth->connectionCount--;
    }else {
      i++;
    }
  }


}

void synthDestroy(synth_t *synth)
{
  if (synth == NULL) {
    return;
  }
  for (size_t i = 0; i < synth->moduleCount; i++) {
    module_t *module = synth->modules[i];
    moduleOps[module->type].destroy(module->state);
    free(module);
  }

  free(synth->modules);
  free(synth->connections);

  synth->modules = NULL;
  synth->connections = NULL;

  synth->moduleCount = 0;
  synth->connectionCount = 0;

  synth->capacity = 0;
  synth->connectionCap = 0;
}

bool synthConnect(synth_t *synth, moduleId_t source, uint32_t sourcePort,
    moduleId_t destination, uint32_t destinationPort)
{
  if (synth->connectionCount >= synth->connectionCap) {
    size_t newCapacity = synth->connectionCap == 0 ? 4 : synth->connectionCap * 2;

    connection_t *newConnections = realloc(synth->connections,
                       newCapacity * sizeof(*newConnections));

    if (newConnections == NULL) {
        return false;
    }

    synth->connections = newConnections;
    synth->connectionCap = newCapacity;
  }
  connection_t *connection = &synth->connections[synth->connectionCount];

  connection->source = source;
  connection->sourcePort = sourcePort;
  connection->destination = destination;
  connection->destinationPort = destinationPort;

  synth->connectionCount++;
  return true;
}

bool synthDisconnect(synth_t *synth, moduleId_t source, uint32_t sourcePort,
    moduleId_t destination, uint32_t destinationPort)
{
  for (size_t i = 0; i < synth->connectionCount; i++) {
    connection_t *connection = &synth->connections[i];

    if (connection->source == source && connection->sourcePort == sourcePort &&
        connection->destination == destination && connection->destinationPort == destinationPort) {

      synth->connections[i] =
          synth->connections[synth->connectionCount - 1];

      synth->connectionCount--;

      return true;
    }
  }

  return false;
}

float synthGenerateSample(synth_t *synth)
{
  
}
