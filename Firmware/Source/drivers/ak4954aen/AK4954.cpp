#ifdef TESTS

#include <drivers/common/fake_config.h>
#include <drivers/common/BitUtils.h>

#else
#include <i2c.h>
#include <drivers/common/hal_config.h>
#include <drivers/common/BitUtils.h>
#include <common/Settings.h>

#endif

#include "AK4954.h"
#include "AK4954reg.h"

AK4954::AK4954() = default;

void AK4954::Init()
{
  this->i2c = new I2CDriver(&MAIN_I2C, AK4954_I2C_ADDR, false);
}


void AK4954::SetBeepFrequency(uint8_t freq)
{
  uint8_t result = 0;
  this->i2c->Read(BEEP_FREQUENCY_REG, &result, 1);
  bool on = bitg(result, BPCNT_BIT);//result & BPCNT_BIT;
  bits(&freq, BPCNT_BIT, on);
  this->i2c->Write(BEEP_FREQUENCY_REG, &freq, 1);
}

void AK4954::SetBeepOnTime(uint8_t time)
{
  this->i2c->Write(BEEP_ON_TIME_REG, &time, 1);
}

void AK4954::SetBeepOffTime(uint8_t time)
{
  this->i2c->Write(BEEP_OFF_TIME_REG, &time, 1);
}

void AK4954::SetBeepRepeatCount(uint8_t times)
{
  this->i2c->Write(BEEP_REPEAT_COUNT_REG, &times, 1);
}

void AK4954::SetBeepVolume(uint8_t volume)
{
  uint8_t result = 0;
  this->i2c->Read(BEEP_VOLUME_REG, &result, 1);
  bool on = bitg(result, BPOUT_BIT);
  bits(&volume, BPOUT_BIT, on);
  this->i2c->Write(BEEP_VOLUME_REG, &volume, 1);
}

void AK4954::Beep(bool on)
{
  uint8_t result = 0;
  this->i2c->Read(BEEP_VOLUME_REG, &result, 1);
  bits(&result, BPOUT_BIT, on);
  this->i2c->Write(BEEP_VOLUME_REG, &result, 1);
}

void AK4954::SetBeepContinuous(bool continuous)
{
  uint8_t result = 0;
  this->i2c->Read(BEEP_FREQUENCY_REG, &result, 1);
  bits(&result, BPCNT_BIT, continuous);
  this->i2c->Write(BEEP_FREQUENCY_REG, &result, 1);
}

void AK4954::SetBeepPower(bool on)
{
  uint8_t result = 0;
  this->i2c->Read(POWER_MAN_1_REG, &result, 1);
  bits(&result, PMBP_BIT, on);
  this->i2c->Write(POWER_MAN_1_REG, &result, 1);
}

void AK4954::SetHeadphonesAmp(bool rightOn, bool leftOn)
{
  uint8_t result = 0;
  this->i2c->Read(POWER_MAN_2_REG, &result, 1);
  bits(&result, PMHPL_BIT, leftOn);
  bits(&result, PMHPR_BIT, rightOn);
  this->i2c->Write(POWER_MAN_2_REG, &result, 1);
}

void AK4954::ResetPower1()
{
  this->i2c->Write(POWER_MAN_1_REG, 0x00, 1);
}

void AK4954::SetClocksUp()
{
  uint8_t result = 0;
  this->i2c->Write(POWER_MAN_1_REG, &result, 1);
  //initial bit mode
  this->i2c->Read(MODE_CONTROL_1_REG, &result, 1);
  //32 bit i2s!!!
  bits(&result, DIF0_BIT, true);
  bits(&result, DIF1_BIT, true);
  bits(&result, DIF2_BIT, true);
  //12mhz??
  this->i2c->Write(MODE_CONTROL_1_REG, &result, 1);

  this->i2c->Read(MODE_CONTROL_2_REG, &result, 1);
  this->i2c->Write(MODE_CONTROL_2_REG, &result, 1);

  this->i2c->Read(POWER_MAN_1_REG, &result, 1);
  bits(&result, PMVCM_BIT, true);
  this->i2c->Write(POWER_MAN_1_REG, &result, 1);

  this->i2c->Read(POWER_MAN_2_REG, &result, 1);
  bits(&result, PMPLL_BIT, true);
  this->i2c->Write(POWER_MAN_2_REG, &result, 1);
}


void AK4954::Loopback()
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

void AK4954::Record()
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

void AK4954::Playback()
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

I2CDriver *AK4954::getI2C() const
{
  return i2c;
}

void AK4954::SetMicPower(bool on, uint8_t powerPin)
{
  uint8_t result = 0;
  this->i2c->Read(SIGNAL_SELECT_1_REG, &result, 1);
  bits(&result, PMMP_BIT, on);
  bits(&result, MPSEL_BIT, powerPin);
  this->i2c->Write(SIGNAL_SELECT_1_REG, &result, 1);
}

void AK4954::SetMicGain(uint8_t gain)
{
  uint8_t result = 0;
  this->i2c->Read(SIGNAL_SELECT_1_REG, &result, 1);
  bits(&result, MGAIN0_BIT, bitg(gain, MGAIN0_BIT));
  bits(&result, MGAIN1_BIT, bitg(gain, MGAIN1_BIT));
  bits(&result, MGAIN2_BIT, bitg(gain, MGAIN2_BIT));
  this->i2c->Write(SIGNAL_SELECT_1_REG, &result, 1);
}

void AK4954::SetMicSource(uint8_t mask)
{
  uint8_t result = 0;
  this->i2c->Read(SIGNAL_SELECT_2_REG, &result, 1);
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
  this->i2c->Write(SIGNAL_SELECT_2_REG, &result, 1);
}

void AK4954::SetMicAmp(bool rightOn, bool leftOn)
{
  uint8_t result = 0;
  this->i2c->Read(POWER_MAN_1_REG, &result, 1);
  bits(&result, PMADL_BIT, leftOn);
  bits(&result, PMADR_BIT, rightOn);
  this->i2c->Write(POWER_MAN_1_REG, &result, 1);
}

void AK4954::SetPath(bool pmdrc, bool pfdac, bool adcpf, bool pfsdo)
{
  uint8_t result = 0;
  this->i2c->Read(DIGITAL_FILTER_MODE_REG, &result, 1);
  bits(&result, PMDRC_BIT, pmdrc);
  bits(&result, PFDAC_BIT, pfdac);
  bits(&result, ADCPF_BIT, adcpf);
  bits(&result, PFSDO_BIT, pfsdo);
  this->i2c->Write(DIGITAL_FILTER_MODE_REG, &result, 1);
}

void AK4954::SetDacPower(bool on)
{
  uint8_t result = 0;
  this->i2c->Read(POWER_MAN_1_REG, &result, 1);
  bits(&result, PMDAC_BIT, on);
  this->i2c->Write(POWER_MAN_1_REG, &result, 1);
}

void AK4954::SetFilterPower(bool on)
{
  uint8_t result = 0;
  this->i2c->Read(POWER_MAN_1_REG, &result, 1);
  bits(&result, PMPFIL_BIT, on);
  this->i2c->Write(POWER_MAN_1_REG, &result, 1);
}

void AK4954::SetOutputVolume(uint8_t leftVolume, uint8_t rightVolume)
{
  this->i2c->Write(OUTPUT_VOLUME_LEFT_REG, &leftVolume, 1);
  this->i2c->Write(OUTPUT_VOLUME_RIGHT_REG, &rightVolume, 1);
}

void AK4954::SetAlternateOutputVolume(bool on)
{
  uint8_t result = 0;
  this->i2c->Read(MODE_CONTROL_3_REG, &result, 1);
  bits(&result, DVOLC_BIT, !on);
  this->i2c->Write(MODE_CONTROL_3_REG, &result, 1);
}

void AK4954::SetInputVolume(uint8_t leftVolume, uint8_t rightVolume)
{
  this->i2c->Write(INPUT_VOLUME_LEFT_REG, &leftVolume, 1);
  this->i2c->Write(INPUT_VOLUME_RIGHT_REG, &rightVolume, 1);
}

void AK4954::SetAlternateInputVolume(bool on)
{
  uint8_t result = 0;
  this->i2c->Read(MODE_CONTROL_3_REG, &result, 1);
  bits(&result, IVOLC_BIT, !on);
  this->i2c->Write(MODE_CONTROL_3_REG, &result, 1);
}

void AK4954::SetAutoLevelConrol(bool on)
{
  uint8_t result = 0;
  this->i2c->Read(ALC_MODE_CONTROL_1, &result, 1);
  bits(&result, ALC_BIT, on);
  this->i2c->Write(ALC_MODE_CONTROL_1, &result, 1);
}

void AK4954::SoftMute(bool muted)
{
  uint8_t result = 0;
  this->i2c->Read(MODE_CONTROL_3_REG, &result, 1);
  bits(&result, SMUTE_BIT, muted);
  this->i2c->Write(MODE_CONTROL_3_REG, &result, 1);
}

void AK4954::SetHighPassFilter(bool on)
{
  uint8_t result = 0;
  this->i2c->Read(DIGITAL_FILTER_SELECT1, &result, 1);
  bits(&result, HPFAD_BIT, on);
  this->i2c->Write(DIGITAL_FILTER_SELECT1, &result, 1);
}

void AK4954::SetAdcSharpRollOffFilter(bool shortDelay)
{
  uint8_t result = 0;
  this->i2c->Read(DIGITAL_FILTER_SELECT1, &result, 1);
  bits(&result, SDAD_BIT, shortDelay);
  this->i2c->Write(DIGITAL_FILTER_SELECT1, &result, 1);
}

void AK4954::SetHighPassCutOffFrequency(uint8_t cutoff)
{
  uint8_t result = 0;
  this->i2c->Read(DIGITAL_FILTER_SELECT1, &result, 1);
  bits(&result, HPFC0_BIT, bitg(cutoff, 1 << 0));
  bits(&result, HPFC1_BIT, bitg(cutoff, 1 << 1));
  this->i2c->Write(DIGITAL_FILTER_SELECT1, &result, 1);
}
