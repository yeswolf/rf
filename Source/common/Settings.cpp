//
// Created by jetbrains on 18.03.2020.
//

#include <drivers/common/hal_config.h>
#include "Settings.h"


Settings::Settings()
{
  this->i2c = new I2CDriver(&MAIN_I2C, FLASH_ADDR, false);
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
  this->i2c->Write(0x00, bytes, TOTAL_KEYS);
}

void Settings::load()
{
  uint8_t bytes[TOTAL_KEYS] ={0};
  this->i2c->Read(0x00, bytes, TOTAL_KEYS);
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
}

I2CDriver *Settings::getI2C() const
{
  return i2c;
}
