//
// Created by jetbrains on 1/6/21.
//

#include <cmsis_os2.h>
#include <FreeRTOS.h>
#include <task.h>
#include <common/Globals.h>
#include "SettingsSource.h"

SettingsSource::SettingsSource(I2CSource *i2C) : i2c(i2C)
{}

Settings SettingsSource::ReadSettings()
{
  Settings settings;
  uint8_t address = 0x00;
  settings.mode = ReadInt(address);
  address++;
  settings.mute = ReadInt(address);
  address++;
  settings.inputSource = static_cast<Input>(ReadInt(address));
  address++;
  settings.outputSource = static_cast<Output>(ReadInt(address));
  address++;
  settings.inputGain = ReadInt(address);
  address++;
  settings.inputVolume = ReadInt(address);
  address++;
  settings.outputVolume = ReadInt(address);
  address++;
  settings.name = ReadString(address);
  return settings;
}

void SettingsSource::SaveSettings(Settings settings)
{
  uint8_t address = 0x00;
  address = SaveInt(address, settings.mode);
  address = SaveInt(address, settings.mute);
  address = SaveInt(address, settings.inputSource);
  address = SaveInt(address, settings.outputSource);
  address = SaveInt(address, settings.inputGain);
  address = SaveInt(address, settings.inputVolume);
  address = SaveInt(address, settings.outputVolume);
  address = SaveString(address, settings.name);
}

uint8_t SettingsSource::SaveInt(uint8_t address, uint8_t value)
{
  i2c->Write(&value, 1, address);
  sys.Delay(WRITE_DELAY);
  return address + 1;
}

uint8_t SettingsSource::SaveString(uint8_t address, std::string value)
{
  unsigned int length = value.length();
  address = SaveInt(address, length);

  uint8_t *stringBuffer = (uint8_t *) value.c_str();
  for (int i = 0; i < length; ++i)
  {
    address = SaveInt(address, stringBuffer[i]);
  }

  SaveInt(address, 0);
  return address + MAX_STRING_SIZE;
}

uint8_t SettingsSource::ReadInt(uint8_t address)
{
  uint8_t value = 0;
  this->i2c->Read(&value, 1, address);
  return value;
}

std::string SettingsSource::ReadString(uint8_t address)
{
  uint8_t length = ReadInt(address);
  uint8_t nameBuffer[MAX_STRING_SIZE] = {0};
  address++;
  this->i2c->Read(nameBuffer, length, address);
  return std::string(nameBuffer, nameBuffer+length);
}
