//
// Created by jetbrains on 03.03.2020.
//

#ifndef MARI_AK4954_H
#define MARI_AK4954_H
#ifdef __cplusplus
extern "C" {
#endif
#include <drivers/I2CDriver.h>
#include <drivers/Gpio.h>

class AK4954 {
private:
  I2CDriver* i2c;
public:
  I2CDriver *getI2C() const;

public:
  AK4954();

  void Init();

  void SetBeepFrequency(uint8_t freq);

  void SetBeepOnTime(uint8_t time);

  void SetBeepOffTime(uint8_t time);

  void SetBeepRepeatCount(uint8_t times);

  void SetBeepVolume(uint8_t volume);

  void Beep(bool on);

  void SetBeepContinuous(bool continuous);

  void SetBeepPower(bool on);

  void SetHeadphonesAmp(bool rightOn, bool leftOn);

  void ResetPower1();

  void SetClocksUp();

  void SetMicPower(bool on, uint8_t powerPin);

  void SetMicGain(uint8_t gain);

  void SetMicSource(uint8_t mask);

  void SetMicAmp(bool rightOn, bool leftOn);

  void SetPath(bool pmdrc, bool pfdac, bool adcpf, bool pfsdo);

  void SetDacPower(bool on);

  void SetFilterPower(bool on);

  void SetOutputVolume(uint8_t leftVolume, uint8_t rightVolume);

  void SetAlternateOutputVolume(bool on);

  void SetInputVolume(uint8_t leftVolume, uint8_t rightVolume);

  void SetAlternateInputVolume(bool on);

  void SetAutoLevelConrol(bool on);

  void Loopback();

  void Record();

  void Playback();

  void SoftMute(bool muted);

  void SetHighPassFilter(bool on);

  void SetAdcSharpRollOffFilter(bool on);

  void SetHighPassCutOffFrequency(uint8_t cutoff);
};
#ifdef __cplusplus
}
#endif
#endif //MARI_AK4954_H
