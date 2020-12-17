//
// Created by jetbrains on 11/27/20.
//

#include "CodecRepository.h"

void CodecRepository::SetBeepFrequency(uint8_t freq)
{
  codecSource->SetBeepFrequency(freq);
}

void CodecRepository::SetBeepOnTime(uint8_t time)
{
  codecSource->SetBeepOnTime(time);
}

void CodecRepository::SetBeepOffTime(uint8_t time)
{
  codecSource->SetBeepOffTime(time);
}

void CodecRepository::SetBeepRepeatCount(uint8_t times)
{
  codecSource->SetBeepRepeatCount(times);
}

void CodecRepository::SetBeepVolume(uint8_t volume)
{
  codecSource->SetBeepVolume(volume);
}

void CodecRepository::Beep(bool on)
{
  codecSource->Beep(on);
}

void CodecRepository::SetBeepContinuous(bool continuous)
{
  codecSource->SetBeepContinuous(continuous);
}

void CodecRepository::SetBeepPower(bool on)
{
  codecSource->SetBeepPower(on);
}

void CodecRepository::SetHeadphonesAmp(bool rightOn, bool leftOn)
{
  codecSource->SetHeadphonesAmp(rightOn, leftOn);
}

void CodecRepository::ResetPower1()
{
  codecSource->ResetPower1();
}

void CodecRepository::SetClocksUp()
{
  codecSource->SetClocksUp();
}

void CodecRepository::SetMicPower(bool on, uint8_t powerPin)
{
  codecSource->SetMicPower(on, powerPin);
}

void CodecRepository::SetMicGain(uint8_t gain)
{
  codecSource->SetMicGain(gain);
}

void CodecRepository::SetMicSource(uint8_t mask)
{
  codecSource->SetMicSource(mask);
}

void CodecRepository::SetMicAmp(bool rightOn, bool leftOn)
{
  codecSource->SetMicAmp(rightOn, leftOn);
}

void CodecRepository::SetPath(bool pmdrc, bool pfdac, bool adcpf, bool pfsdo)
{
  codecSource->SetPath(pmdrc, pfdac, adcpf, pfsdo);
}

void CodecRepository::SetDacPower(bool on)
{
  codecSource->SetDacPower(on);
}

void CodecRepository::SetFilterPower(bool on)
{
  codecSource->SetFilterPower(on);
}

void CodecRepository::SetOutputVolume(uint8_t leftVolume, uint8_t rightVolume)
{
  codecSource->SetOutputVolume(leftVolume, rightVolume);
}

void CodecRepository::SetAlternateOutputVolume(bool on)
{
  codecSource->SetAlternateOutputVolume(on);
}

void CodecRepository::SetInputVolume(uint8_t leftVolume, uint8_t rightVolume)
{
  codecSource->SetInputVolume(leftVolume, rightVolume);
}

void CodecRepository::SetAlternateInputVolume(bool on)
{
  codecSource->SetAlternateInputVolume(on);
}

void CodecRepository::SetAutoLevelConrol(bool on)
{
  codecSource->SetAutoLevelConrol(on);
}

void CodecRepository::SoftMute(bool muted)
{
  codecSource->SoftMute(muted);
}

void CodecRepository::SetHighPassFilter(bool on)
{
  codecSource->SetHighPassFilter(on);
}

void CodecRepository::SetAdcSharpRollOffFilter(bool on)
{
  codecSource->SetAdcSharpRollOffFilter(on);
}

void CodecRepository::SetHighPassCutOffFrequency(uint8_t cutoff)
{
  codecSource->SetHighPassCutOffFrequency(cutoff);
}
