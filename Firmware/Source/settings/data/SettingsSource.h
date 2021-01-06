//
// Created by jetbrains on 1/6/21.
//

#ifndef RF_SETTINGSSOURCE_H
#define RF_SETTINGSSOURCE_H

#include <common/data/I2CSource.h>
#include "Settings.h"

#define MAX_STRING_SIZE 256
#define WRITE_DELAY 5

class SettingsSource {
public:
  I2CSource* i2c;

  SettingsSource(I2CSource *i2C);

  Settings ReadSettings();

  void SaveSettings(Settings settings);

  uint8_t SaveInt(uint8_t address, uint8_t value);

  uint8_t SaveString(uint8_t address, std::string value);

  uint8_t ReadInt(uint8_t address);

  std::string ReadString(uint8_t address);
};

#endif //RF_SETTINGSSOURCE_H
