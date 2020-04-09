//
// Created by jetbrains on 18.03.2020.
//

#ifndef MARI_SETTINGS_H
#define MARI_SETTINGS_H

#include <cstdint>
#include <drivers/ak4954aen/AK4954reg.h>

enum Mode {
  TX,
  RX
};

enum Input {
  LINEIN,
  MIC,
};

enum Output {
  HEADPHONES,
  SPEAKERS,
  LINEOUT
};

class Settings {
public:
  Mode mode;
  bool mute;
  Input inputSource = LINEIN;
  Output outputSource = HEADPHONES;
  uint8_t inputGain = INPUT_GAIN_0DB;
  uint8_t inputVolume = INPUT_VOLUME_ZERO_DB_VALUE;
  uint8_t outputVolume = OUTPUT_VOLUME_ZERO_DB_VALUE;
  void save();
  void load();
};

extern Settings settings;
#endif //MARI_SETTINGS_H
