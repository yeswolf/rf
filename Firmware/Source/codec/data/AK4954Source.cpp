#ifdef TESTS

#include <drivers/common/fake_config.h>
#include <drivers/common/BitUtils.h>

#else

#include <i2c.h>
#include <drivers/common/hal_config.h>
#include <drivers/common/BitUtils.h>
#include <settings/data/Settings.h>

#endif

#include "AK4954Source.h"
#include "AK4954reg.h"

AK4954Source::AK4954Source() : ICodecSource(&MAIN_I2C, AK4954_I2C_ADDR, false)
{}

void AK4954Source::SetBeepFrequency(uint8_t freq)
{
  uint8_t result = 0;
  this->Read(&result, 1, BEEP_FREQUENCY_REG);
  bool on = bitg(result, BPCNT_BIT);//result & BPCNT_BIT;
  bits(&freq, BPCNT_BIT, on);
  this->Write(&freq, 1, BEEP_FREQUENCY_REG);
}

void AK4954Source::SetBeepOnTime(uint8_t time)
{
  this->Write(&time, 1, BEEP_ON_TIME_REG);
}

void AK4954Source::SetBeepOffTime(uint8_t time)
{
  this->Write(&time, 1, BEEP_OFF_TIME_REG);
}

void AK4954Source::SetBeepRepeatCount(uint8_t times)
{
  this->Write(&times, 1, BEEP_REPEAT_COUNT_REG);
}

void AK4954Source::SetBeepVolume(uint8_t volume)
{
  uint8_t result = 0;
  this->Read(&result, 1, BEEP_VOLUME_REG);
  bool on = bitg(result, BPOUT_BIT);
  bits(&volume, BPOUT_BIT, on);
  this->Write(&volume, 1, BEEP_VOLUME_REG);
}

void AK4954Source::Beep(bool on)
{
  uint8_t result = 0;
  this->Read(&result, 1, BEEP_VOLUME_REG);
  bits(&result, BPOUT_BIT, on);
  this->Write(&result, 1, BEEP_VOLUME_REG);
}

void AK4954Source::SetBeepContinuous(bool continuous)
{
  uint8_t result = 0;
  this->Read(&result, 1, BEEP_FREQUENCY_REG);
  bits(&result, BPCNT_BIT, continuous);
  this->Write(&result, 1, BEEP_FREQUENCY_REG);
}

void AK4954Source::SetBeepPower(bool on)
{
  uint8_t result = 0;
  this->Read(&result, 1, POWER_MAN_1_REG);
  bits(&result, PMBP_BIT, on);
  this->Write(&result, 1, POWER_MAN_1_REG);
}

void AK4954Source::SetHeadphonesAmp(bool rightOn, bool leftOn)
{
  uint8_t result = 0;
  this->Read(&result, 1, POWER_MAN_2_REG);
  bits(&result, PMHPL_BIT, leftOn);
  bits(&result, PMHPR_BIT, rightOn);
  this->Write(&result, 1, POWER_MAN_2_REG);
}

void AK4954Source::ResetPower1()
{
  this->Write(0x00, 1, POWER_MAN_1_REG);
}

void AK4954Source::SetClocksUp()
{
  uint8_t result = 0;
  this->Write(&result, 1, POWER_MAN_1_REG);
  //initial bit mode
  this->Read(&result, 1, MODE_CONTROL_1_REG);
  //32 bit i2s!!!
  bits(&result, DIF0_BIT, true);
  bits(&result, DIF1_BIT, true);
  bits(&result, DIF2_BIT, true);
  //12mhz??
  this->Write(&result, 1, MODE_CONTROL_1_REG);
  this->Read(&result, 1, MODE_CONTROL_2_REG);
  this->Write(&result, 1, MODE_CONTROL_2_REG);
  this->Read(&result, 1, POWER_MAN_1_REG);
  bits(&result, PMVCM_BIT, true);
  this->Write(&result, 1, POWER_MAN_1_REG);
  this->Read(&result, 1, POWER_MAN_2_REG);
  bits(&result, PMPLL_BIT, true);
  this->Write(&result, 1, POWER_MAN_2_REG);
}


void AK4954Source::Loopback()
{
  SetMicSource(LINE_IN);
  SetMicPower(true, 1);
  SetMicGain(0b00000001);
  SetPath(0, 1, 1, 1);
  SetMicAmp(true, true);
  SetDacPower(true);
  uint8_t volume = 0b00100000;
  SetAutoLevelConrol(false);
  SetAlternateInputVolume(true);
  SetInputVolume(150, 150);
  SetAlternateOutputVolume(true);
  SetOutputVolume(90, 90);
  SetFilterPower(true);
  SetHeadphonesAmp(true, true);
}

void AK4954Source::Record()
{
  SetMicSource(LINE_IN);
  SetMicGain(INPUT_GAIN_6DB);
  SetPath(0, 0, 1, 1);
  SetMicAmp(true, true);
  uint8_t volume = 0b00100000;
  SetAutoLevelConrol(false);
  SetAlternateInputVolume(true);
  SetInputVolume(150, 150);
  SetFilterPower(true);
  SetMicPower(true, 1);
}

void AK4954Source::Playback()
{
  SetPath(0, 1, 0, 0);
  uint8_t volume = 0b00100000;
  SetAutoLevelConrol(false);
  SetAlternateOutputVolume(true);
  SetOutputVolume(90, 90);
  SetFilterPower(true);
  SetDacPower(true);
  SetHeadphonesAmp(true, true);
}

void AK4954Source::SetMicPower(bool on, uint8_t powerPin)
{
  uint8_t result = 0;
  this->Read(&result, 1, SIGNAL_SELECT_1_REG);
  bits(&result, PMMP_BIT, on);
  bits(&result, MPSEL_BIT, powerPin);
  this->Write(&result, 1, SIGNAL_SELECT_1_REG);
}

void AK4954Source::SetMicGain(uint8_t gain)
{
  uint8_t result = 0;
  this->Read(&result, 1, SIGNAL_SELECT_1_REG);
  bits(&result, MGAIN0_BIT, bitg(gain, MGAIN0_BIT));
  bits(&result, MGAIN1_BIT, bitg(gain, MGAIN1_BIT));
  bits(&result, MGAIN2_BIT, bitg(gain, MGAIN2_BIT));
  this->Write(&result, 1, SIGNAL_SELECT_1_REG);
}

void AK4954Source::SetMicSource(uint8_t mask)
{
  uint8_t result = 0;
  this->Read(&result, 1, SIGNAL_SELECT_2_REG);
  switch (mask)
  {
    case INTERNAL_MIC:
    {
      bits(&result, INL1_BIT, false);
      bits(&result, INL0_BIT, false);
      bits(&result, INR1_BIT, false);
      bits(&result, INR0_BIT, false);
    }
      break;
    case EXTERNAL_MIC:
    {
      bits(&result, INL1_BIT, false);
      bits(&result, INL0_BIT, true);
      bits(&result, INR1_BIT, false);
      bits(&result, INR0_BIT, true);
    }
      break;
    case LINE_IN:
    {
      bits(&result, INL1_BIT, true);
      bits(&result, INL0_BIT, false);
      bits(&result, INR1_BIT, true);
      bits(&result, INR0_BIT, false);
    }
      break;
  }
  this->Write(&result, 1, SIGNAL_SELECT_2_REG);
}

void AK4954Source::SetMicAmp(bool rightOn, bool leftOn)
{
  uint8_t result = 0;
  this->Read(&result, 1, POWER_MAN_1_REG);
  bits(&result, PMADL_BIT, leftOn);
  bits(&result, PMADR_BIT, rightOn);
  this->Write(&result, 1, POWER_MAN_1_REG);
}

void AK4954Source::SetPath(bool pmdrc, bool pfdac, bool adcpf, bool pfsdo)
{
  uint8_t result = 0;
  this->Read(&result, 1, DIGITAL_FILTER_MODE_REG);
  bits(&result, PMDRC_BIT, pmdrc);
  bits(&result, PFDAC_BIT, pfdac);
  bits(&result, ADCPF_BIT, adcpf);
  bits(&result, PFSDO_BIT, pfsdo);
  this->Write(&result, 1, DIGITAL_FILTER_MODE_REG);
}

void AK4954Source::SetDacPower(bool on)
{
  uint8_t result = 0;
  this->Read(&result, 1, POWER_MAN_1_REG);
  bits(&result, PMDAC_BIT, on);
  this->Write(&result, 1, POWER_MAN_1_REG);
}

void AK4954Source::SetFilterPower(bool on)
{
  uint8_t result = 0;
  this->Read(&result, 1, POWER_MAN_1_REG);
  bits(&result, PMPFIL_BIT, on);
  this->Write(&result, 1, POWER_MAN_1_REG);
}

void AK4954Source::SetOutputVolume(uint8_t leftVolume, uint8_t rightVolume)
{
  this->Write(&leftVolume, 1, OUTPUT_VOLUME_LEFT_REG);
  this->Write(&rightVolume, 1, OUTPUT_VOLUME_RIGHT_REG);
}

void AK4954Source::SetAlternateOutputVolume(bool on)
{
  uint8_t result = 0;
  this->Read(&result, 1,MODE_CONTROL_3_REG);
  bits(&result, DVOLC_BIT, !on);
  this->Write(&result, 1,MODE_CONTROL_3_REG);
}

void AK4954Source::SetInputVolume(uint8_t leftVolume, uint8_t rightVolume)
{
  this->Write(&leftVolume, 1, INPUT_VOLUME_LEFT_REG);
  this->Write(&rightVolume, 1, INPUT_VOLUME_RIGHT_REG);
}

void AK4954Source::SetAlternateInputVolume(bool on)
{
  uint8_t result = 0;
  this->Read(&result, 1, MODE_CONTROL_3_REG);
  bits(&result, IVOLC_BIT, !on);
  this->Write(&result, 1, MODE_CONTROL_3_REG);
}

void AK4954Source::SetAutoLevelConrol(bool on)
{
  uint8_t result = 0;
  this->Read(&result, 1, ALC_MODE_CONTROL_1);
  bits(&result, ALC_BIT, on);
  this->Write(&result, 1, ALC_MODE_CONTROL_1);
}

void AK4954Source::SoftMute(bool muted)
{
  uint8_t result = 0;
  this->Read(&result, 1, MODE_CONTROL_3_REG);
  bits(&result, SMUTE_BIT, muted);
  this->Write(&result, 1, MODE_CONTROL_3_REG);
}

void AK4954Source::SetHighPassFilter(bool on)
{
  uint8_t result = 0;
  this->Read(&result, 1, DIGITAL_FILTER_SELECT1);
  bits(&result, HPFAD_BIT, on);
  this->Write(&result, 1, DIGITAL_FILTER_SELECT1);
}

void AK4954Source::SetAdcSharpRollOffFilter(bool shortDelay)
{
  uint8_t result = 0;
  this->Read(&result, 1, DIGITAL_FILTER_SELECT1);
  bits(&result, SDAD_BIT, shortDelay);
  this->Write(&result, 1, DIGITAL_FILTER_SELECT1);
}

void AK4954Source::SetHighPassCutOffFrequency(uint8_t cutoff)
{
  uint8_t result = 0;
  this->Read(&result, 1, DIGITAL_FILTER_SELECT1);
  bits(&result, HPFC0_BIT, bitg(cutoff, 1 << 0));
  bits(&result, HPFC1_BIT, bitg(cutoff, 1 << 1));
  this->Write(&result, 1, DIGITAL_FILTER_SELECT1);
}

