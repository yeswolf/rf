//
// Created by jetbrains on 11/19/20.
//

#ifndef RF_ICODECSOURCE_H
#define RF_ICODECSOURCE_H

#include "common/data/I2CSource.h"

class ICodecSource: public I2CSource {
public:
  ICodecSource(I2C_HandleTypeDef *hi2C, uint16_t address, bool dma);

  virtual void SetBeepFrequency(uint8_t freq) = 0;

  virtual void SetBeepOnTime(uint8_t time) = 0;

  virtual void SetBeepOffTime(uint8_t time) = 0;

  virtual void SetBeepRepeatCount(uint8_t times) = 0;

  virtual void SetBeepVolume(uint8_t volume) = 0;

  virtual void Beep(bool on) = 0;

  virtual void SetBeepContinuous(bool continuous) = 0;

  virtual void SetBeepPower(bool on) = 0;

  virtual void SetHeadphonesAmp(bool rightOn, bool leftOn) = 0;

  virtual void ResetPower1() = 0;

  virtual void SetClocksUp() = 0;

  virtual void SetMicPower(bool on, uint8_t powerPin) = 0;

  virtual void SetMicGain(uint8_t gain) = 0;

  virtual void SetMicSource(uint8_t mask) = 0;

  virtual void SetMicAmp(bool rightOn, bool leftOn) = 0;

  virtual void SetPath(bool pmdrc, bool pfdac, bool adcpf, bool pfsdo) = 0;

  virtual void SetDacPower(bool on) = 0;

  virtual void SetFilterPower(bool on) = 0;

  virtual void SetOutputVolume(uint8_t leftVolume, uint8_t rightVolume) = 0;

  virtual void SetAlternateOutputVolume(bool on) = 0;

  virtual void SetInputVolume(uint8_t leftVolume, uint8_t rightVolume) = 0;

  virtual void SetAlternateInputVolume(bool on) = 0;

  virtual void SetAutoLevelConrol(bool on) = 0;

  virtual void Loopback() = 0;

  virtual void Record() = 0;

  virtual void Playback() = 0;

  virtual void SoftMute(bool muted) = 0;

  virtual void SetHighPassFilter(bool on) = 0;

  virtual void SetAdcSharpRollOffFilter(bool on) = 0;

  virtual void SetHighPassCutOffFrequency(uint8_t cutoff) = 0;
};

#endif //RF_ICODECSOURCE_H
