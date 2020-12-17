//
// Created by jetbrains on 11/27/20.
//

#ifndef RF_CODECREPOSITORY_H
#define RF_CODECREPOSITORY_H

#include "ICodecRepository.h"

class CodecRepository : public ICodecRepository {
public:
  void SetBeepFrequency(uint8_t freq) override;

  void SetBeepOnTime(uint8_t time) override;

  void SetBeepOffTime(uint8_t time) override;

  void SetBeepRepeatCount(uint8_t times) override;

  void SetBeepVolume(uint8_t volume) override;

  void Beep(bool on) override;

  void SetBeepContinuous(bool continuous) override;

  void SetBeepPower(bool on) override;

  void SetHeadphonesAmp(bool rightOn, bool leftOn) override;

  void ResetPower1() override;

  void SetClocksUp() override;

  void SetMicPower(bool on, uint8_t powerPin) override;

  void SetMicGain(uint8_t gain) override;

  void SetMicSource(uint8_t mask) override;

  void SetMicAmp(bool rightOn, bool leftOn) override;

  void SetPath(bool pmdrc, bool pfdac, bool adcpf, bool pfsdo) override;

  void SetDacPower(bool on) override;

  void SetFilterPower(bool on) override;

  void SetOutputVolume(uint8_t leftVolume, uint8_t rightVolume) override;

  void SetAlternateOutputVolume(bool on) override;

  void SetInputVolume(uint8_t leftVolume, uint8_t rightVolume) override;

  void SetAlternateInputVolume(bool on) override;

  void SetAutoLevelConrol(bool on) override;

  void SoftMute(bool muted) override;

  void SetHighPassFilter(bool on) override;

  void SetAdcSharpRollOffFilter(bool on) override;

  void SetHighPassCutOffFrequency(uint8_t cutoff) override;
};

#endif //RF_CODECREPOSITORY_H
