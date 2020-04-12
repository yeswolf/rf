//
// Created by jetbrains on 11.03.2020.
//

#ifndef MARI_LOCALIZATION_H
#define MARI_LOCALIZATION_H

#include <cstdint>

using namespace std;
enum LC {
  EN,
  RU
};

enum LC_ID {
  ID_RADIO,
  ID_MODE,
  ID_AUDIO,
  ID_MUTE,
  ID_ABOUT,

  ID_INPUT_SOURCE,
  ID_INPUT_GAIN,
  ID_INPUT_VOLUME,
  ID_OUTPUT_SOURCE,
  ID_OUTPUT_VOLUME,
  ID_EQUALIZER,

  ID_LINE_IN,
  ID_MIC_IN,

  ID_SPEAKERS,
  ID_HEADPHONES,
  ID_LINE_OUT,
  ID_EQ,
  ID_RX,
  ID_TX,
  ID_ON,
  ID_OFF,
  ID_DB
};

struct LocalizedItem {
  uint8_t id;
  const char* message;
};

extern LC currentLocale;

extern LocalizedItem en[];

extern LocalizedItem *locales[];

#define L(ID) locales[currentLocale][ID].message
#endif //MARI_LOCALIZATION_H
