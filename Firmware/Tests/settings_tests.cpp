
#include <settings/data/SettingsSource.h>
#include <settings/data/SettingsRepository.h>
#include <common/Globals_C.h>
#include "catch.hpp"

TEST_CASE("Settings")
{
  I2CSource *i2c = new I2CSource(&MAIN_I2C, FLASH_ADDR, false);
  SettingsSource *settingsSource = new SettingsSource(i2c);
  SettingsRepository *settingsRepository = new SettingsRepository(settingsSource);
  Settings testSettings;
  testSettings.mode = RX;
  testSettings.name = "my custom name";
  testSettings.outputVolume = 101;
  testSettings.inputVolume = 99;
  testSettings.inputGain = DB13;
  testSettings.mute = true;
  testSettings.inputSource = MIC;
  testSettings.outputSource = LINEOUT;
  SECTION("Save")
  {
    settingsRepository->SaveSettings(testSettings);
    uint8_t address = 0;
    REQUIRE(i2c->registers[address++][0] == RX);
    REQUIRE(i2c->registers[address++][0] == true);
    REQUIRE(i2c->registers[address++][0] == MIC);
    REQUIRE(i2c->registers[address++][0] == LINEOUT);
    REQUIRE(i2c->registers[address++][0] == DB13);
    REQUIRE(i2c->registers[address++][0] == 99);
    REQUIRE(i2c->registers[address++][0] == 101);
    uint8_t length = i2c->registers[address++][0];
    REQUIRE(length == testSettings.name.length());
    std::string name = "";
    for (int i = 0; i < length; ++i)
    {
      name += std::string(i2c->registers[address], i2c->registers[address++] + 1);
    }
    REQUIRE(name == testSettings.name);
  }
  SECTION("Load")
  {
    Settings settings;
    REQUIRE(settings.name == "Name");
    REQUIRE(settings.outputSource == HEADPHONES);
    REQUIRE(settings.outputVolume == OUTPUT_VOLUME_ZERO_DB_VALUE);
    REQUIRE(settings.mode == 0);
    REQUIRE(settings.mute == 0);
    REQUIRE(settings.inputGain == INPUT_GAIN_0DB);
    REQUIRE(settings.inputVolume == INPUT_VOLUME_ZERO_DB_VALUE);
    REQUIRE(settings.inputSource == LINEIN);
    settingsRepository->SaveSettings(testSettings);
    settings = settingsRepository->ReadSettings();
    REQUIRE(settings.name == testSettings.name);
    REQUIRE(settings.mute == testSettings.mute);
    REQUIRE(settings.mode == testSettings.mode);
    REQUIRE(settings.outputVolume == testSettings.outputVolume);
    REQUIRE(settings.outputSource == testSettings.outputSource);
    REQUIRE(settings.inputVolume == testSettings.inputVolume);
    REQUIRE(settings.inputGain == testSettings.inputGain);
    REQUIRE(settings.inputSource == testSettings.inputSource);
  }
}