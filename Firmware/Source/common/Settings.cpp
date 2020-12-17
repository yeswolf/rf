//
// Created by jetbrains on 18.03.2020.
//

#include <drivers/common/hal_config.h>
#include <audio.h>
#include "Settings.h"

Settings::Settings()
{
  this->i2c = new I2CSource(&MAIN_I2C, FLASH_ADDR, false);
}

void Settings::bytes(uint8_t *bytes)
{
  uint8_t idx = 0;
  bytes[idx] = this->mode;
  idx++;
  bytes[idx] = this->mute;
  idx++;
  bytes[idx] = this->inputSource;
  idx++;
  bytes[idx] = this->outputSource;
  idx++;
  bytes[idx] = this->inputGain;
  idx++;
  bytes[idx] = this->inputVolume;
  idx++;
  bytes[idx] = this->outputVolume;
  idx++;
  bytes[idx] = this->name.length();
  idx++;
  std::copy(this->name.c_str(), this->name.c_str() + this->name.length(), bytes + idx);
  bytes[TOTAL_SERIALIZE_LENGTH - 1] = '\n';
}

void Settings::save()
{
  uint8_t bytes[TOTAL_KEYS] = {
      static_cast<uint8_t>(this->mode),
      this->mute,
      static_cast<uint8_t>(this->inputSource),
      static_cast<uint8_t>(this->outputSource),
      this->inputGain,
      this->inputVolume,
      this->outputVolume,
  };
  this->i2c->Write(bytes, TOTAL_KEYS, 0x00);
  uint8_t address = 0x00 + TOTAL_KEYS + 1;
  this->name += "\0";
  uint8_t length = name.length();
  this->i2c->Write(&length, 1, address);
  address++;
  this->i2c->Write((uint8_t *) name.c_str(), name.length(), address);
}

void Settings::load()
{
  uint8_t bytes[TOTAL_KEYS] = {0};
  this->i2c->Read(bytes, TOTAL_KEYS, 0x00);
  uint8_t idx = 0;
  this->mode = static_cast<uint32_t>(bytes[idx]);
  idx++;
  this->mute = bytes[idx];
  idx++;
  this->inputSource = static_cast<Input>(bytes[idx]);
  idx++;
  this->outputSource = static_cast<Output>(bytes[idx]);
  idx++;
  this->inputGain = bytes[idx];
  idx++;
  this->inputVolume = bytes[idx];
  idx++;
  this->outputVolume = bytes[idx];
  uint8_t address = 0x00 + TOTAL_KEYS + 1;
  uint8_t nameLength = 0;
  this->i2c->Read(&nameLength, 1, address);
  address++;
  uint8_t nameBuffer[MAX_NAME_LENGTH] = {0};
  this->i2c->Read(nameBuffer, MAX_NAME_LENGTH, address);
  this->name = std::string(nameBuffer, nameBuffer + nameLength);
}

I2CSource *Settings::getI2C() const
{
  return i2c;
}
