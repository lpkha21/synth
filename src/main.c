#include <stdio.h>
#include "miniaudio.h"
#include "mixer.h"
#include "oscillator.h"
#include "filter.h"
#include "synth.h"

#include <stdint.h>
#define SAMPLE_RATE 48000.0f


void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
  // In playback mode copy data to pOutput. In capture mode read data from pInput. In full-duplex mode, both
  // pOutput and pInput will be valid and you can move data from pInput into pOutput. Never process more than
  // frameCount frames
  float *output = (float*)pOutput;
  synth_t *synth = (synth_t*)pDevice->pUserData;
  for(ma_uint32 i = 0; i < frameCount; i++){
    float sample = synthGenerateSample(synth);

    output[2*i] =  sample;
    output[2*i+1] = sample;
  }

  (void)pInput;
}

int main()
{
  ma_device_config config = ma_device_config_init(ma_device_type_playback);
  config.playback.format   = ma_format_f32;   // Set to ma_format_unknown to use the device's native format.
  config.playback.channels = 2;               // Set to 0 to use the device's native channel count.
  config.sampleRate        = SAMPLE_RATE;           // Set to 0 to use the device's native sample rate.
  config.dataCallback      = data_callback;   // This function will be called when miniaudio needs more data.
  
  ma_device device;
  if (ma_device_init(NULL, &config, &device) != MA_SUCCESS) {
      return -1;  // Failed to initialize the device.
  }

  synth_t synth;
  synthInit(&synth, SAMPLE_RATE);

  device.pUserData = (void*)(&synth);

  ma_device_start(&device);
  // Do something here. Probably your program's main loop.

  getchar();  
  ma_device_uninit(&device);
  return 0;
}
