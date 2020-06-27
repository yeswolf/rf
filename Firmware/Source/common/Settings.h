//
// Created by jetbrains on 18.03.2020.
//

#ifndef MARI_SETTINGS_H
#define MARI_SETTINGS_H

#include <drivers/ak4954aen/AK4954reg.h>
#include <drivers/I2CDriver.h>
#include <i2c.h>
#include "Globals_C.h"
#include <string>
enum Input {
  LINEIN,
  MIC,
};

enum Output {
  HEADPHONES,
  SPEAKERS,
  LINEOUT
};

#define TOTAL_KEYS 7
#define MAX_NAME_LENGTH 20
#define TOTAL_SERIALIZE_LENGTH (TOTAL_KEYS + MAX_NAME_LENGTH + 1 + 1)
class Settings {
private:
  I2CDriver* i2c;
public:
  I2CDriver *getI2C() const;

public:
  uint32_t mode;
  bool mute;
  Input inputSource = LINEIN;
  Output outputSource = HEADPHONES;
  uint8_t inputGain = INPUT_GAIN_0DB;
  uint8_t inputVolume = INPUT_VOLUME_ZERO_DB_VALUE;
  uint8_t outputVolume = OUTPUT_VOLUME_ZERO_DB_VALUE;
  std::string name = "Name";
  Settings();

  void save();
  void load();
  void bytes(uint8_t* bytes);
};

#endif //MARI_SETTINGS_H
