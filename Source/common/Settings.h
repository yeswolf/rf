//
// Created by jetbrains on 18.03.2020.
//

#ifndef MARI_SETTINGS_H
#define MARI_SETTINGS_H

#include <cstdint>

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
  uint8_t inputVolume = 0;
  uint8_t outputVolume = 90;
  void save();
  void load();
};

extern Settings settings;
#endif //MARI_SETTINGS_H
