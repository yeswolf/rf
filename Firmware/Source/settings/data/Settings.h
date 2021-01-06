//
// Created by jetbrains on 18.03.2020.
//

#ifndef RF_SETTINGS_H
#define RF_SETTINGS_H

#include <codec/data/AK4954reg.h>
#include <common/data/I2CSource.h>
#include <i2c.h>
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

struct Settings {
  uint8_t mode = MODE;
  bool mute = false;
  Input inputSource = LINEIN;
  Output outputSource = HEADPHONES;
  uint8_t inputGain = INPUT_GAIN_0DB;
  uint8_t inputVolume = INPUT_VOLUME_ZERO_DB_VALUE;
  uint8_t outputVolume = OUTPUT_VOLUME_ZERO_DB_VALUE;
  std::string name = std::string ("Name");
};

#endif //RF_SETTINGS_H
