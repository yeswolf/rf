//
// Created by jetbrains on 1/6/21.
//

#ifndef RF_SETTINGSREPOSITORY_H
#define RF_SETTINGSREPOSITORY_H

#include "SettingsSource.h"

class SettingsRepository {
private:
  SettingsSource* source;
public:
  SettingsRepository(SettingsSource *source);

  void SaveSettings(Settings settings);

  Settings ReadSettings();
};

#endif //RF_SETTINGSREPOSITORY_H
