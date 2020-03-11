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
  RADIO,
  MODE,
  AUDIO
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
