#include <codec/data/AK4954Source.h>
#include <codec/data/AK4954reg.h>
#include "catch.hpp"
#include <drivers/common/BitUtils.h>
#include <common/Globals.h>

void ResetRegisters(AK4954Source* source)
{
  for (int i = 0; i < 512; ++i)
  {
    for (int j = 0; j < 512; ++j)
    {
      source->registers[i][j] = 0;
    }
  }
}

TEST_CASE("Utils")
{
  SECTION("Flags")
  {
    uint8_t value = 0b10101110;
    REQUIRE(bitg(value, PMPFIL_BIT) == 1);
    REQUIRE(bitg(value, PMVCM_BIT) == 0);
    REQUIRE(bitg(value, PMBP_BIT) == 1);
    REQUIRE(bitg(value, LSV_BIT) == 1);
    REQUIRE(bitg(value, PMDAC_BIT) == 1);
    REQUIRE(bitg(value, PMADR_BIT) == 1);
    REQUIRE(bitg(value, PMADL_BIT) == 0);
    bits(&value, PMBP_BIT, 0);
    REQUIRE(bitg(value, PMBP_BIT) == 0);
  }
}

TEST_CASE("Loopback", "[AK4954]")
{
  ResetRegisters(&codec);
  codec.SetClocksUp();
  codec.SetMicPower(true, 2);
  codec.SetMicGain(0b00000110);
  REQUIRE(codec.registers[SIGNAL_SELECT_1_REG][0] == 0x1e);
  codec.SetMicSource(LINE_IN);
  REQUIRE(codec.registers[SIGNAL_SELECT_2_REG][0] == 0x0a);
  codec.SetPath(0, 1, 1, 1);
  REQUIRE(codec.registers[DIGITAL_FILTER_MODE_REG][0] == 0x07);
  codec.SetAutoLevelConrol(false);
  REQUIRE(codec.registers[ALC_MODE_CONTROL_1][0] == 0x00);
  codec.SetAlternateInputVolume(true);
  REQUIRE(codec.registers[MODE_CONTROL_3_REG][0] == 0x00);
  codec.SetInputVolume(INPUT_VOLUME_ZERO_DB_VALUE, INPUT_VOLUME_MIN_DB_VALUE);
  REQUIRE(codec.registers[INPUT_VOLUME_LEFT_REG][0] == INPUT_VOLUME_ZERO_DB_VALUE);
  REQUIRE(codec.registers[INPUT_VOLUME_RIGHT_REG][0] == INPUT_VOLUME_MIN_DB_VALUE);
  codec.SetAlternateOutputVolume(true);
  REQUIRE(codec.registers[MODE_CONTROL_3_REG][0] == 0x00);
  codec.SetOutputVolume(OUTPUT_VOLUME_ZERO_DB_VALUE, OUTPUT_VOLUME_ZERO_DB_VALUE);
  REQUIRE(codec.registers[OUTPUT_VOLUME_LEFT_REG][0] == OUTPUT_VOLUME_ZERO_DB_VALUE);
  REQUIRE(codec.registers[OUTPUT_VOLUME_RIGHT_REG][0] == OUTPUT_VOLUME_ZERO_DB_VALUE);
  codec.SetMicAmp(true, true);
  codec.SetDacPower(true);
  codec.SetFilterPower(true);
  REQUIRE(codec.registers[POWER_MAN_1_REG][0] == 0xc7);
  codec.SetHeadphonesAmp(true, true);
  REQUIRE(codec.registers[POWER_MAN_2_REG][0] == 0x34);
}
TEST_CASE("Filters", "[AK4954]"){
  SECTION("Gain")
  {
    ResetRegisters(&codec);
    codec.SetHighPassCutOffFrequency(2);
    REQUIRE(codec.registers[DIGITAL_FILTER_SELECT1][0] == 0b00000100);
    codec.SetAdcSharpRollOffFilter(true);
    REQUIRE(codec.registers[DIGITAL_FILTER_SELECT1][0] == 0b00001100);
    codec.SetHighPassFilter(true);
    REQUIRE(codec.registers[DIGITAL_FILTER_SELECT1][0] == 0b00001101);
  }
}
TEST_CASE("Input volume", "[AK4954]"){
  SECTION("Gain")
  {
    ResetRegisters(&codec);
    codec.SetMicGain(INPUT_GAIN_20DB);
    REQUIRE(codec.registers[SIGNAL_SELECT_1_REG][0] == 0b00000010);
    codec.SetMicGain(INPUT_GAIN_0DB);
    REQUIRE(codec.registers[SIGNAL_SELECT_1_REG][0] == 4);
  }
}

TEST_CASE("Clocks", "[AK4954]")
{
  SECTION("Clocks up")
  {
    ResetRegisters(&codec);
    codec.SetClocksUp();
    REQUIRE(codec.registers[POWER_MAN_1_REG][0] == 0x40);
    REQUIRE(codec.registers[MODE_CONTROL_1_REG][0] == 0x07);
    REQUIRE(codec.registers[MODE_CONTROL_2_REG][0] == 0x00);
    REQUIRE(codec.registers[POWER_MAN_2_REG][0] == 0x04);
  }
}

TEST_CASE("Beep", "[AK4954]")
{
  SECTION("Beep Empty")
  {
    ResetRegisters(&codec);
    REQUIRE(codec.registers[BEEP_VOLUME_REG][0] == 0x00);
    codec.Beep(true);
    REQUIRE(codec.registers[BEEP_VOLUME_REG][0] == 0x80);
    codec.Beep(false);
    REQUIRE(codec.registers[BEEP_VOLUME_REG][0] == 0x00);
  }
  SECTION("Beep With Volume")
  {
    ResetRegisters(&codec);
    codec.SetBeepVolume(0b00010100);
    REQUIRE(codec.registers[BEEP_VOLUME_REG][0] == 0b00010100);
    codec.Beep(true);
    REQUIRE(codec.registers[BEEP_VOLUME_REG][0] == 0b10010100);
    codec.Beep(false);
    REQUIRE(codec.registers[BEEP_VOLUME_REG][0] == 0b00010100);
  }
}