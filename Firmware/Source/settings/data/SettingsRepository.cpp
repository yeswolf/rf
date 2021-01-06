//
// Created by jetbrains on 1/6/21.
//

#include "SettingsRepository.h"

SettingsRepository::SettingsRepository(SettingsSource *source) : source(source)
{}

void SettingsRepository::SaveSettings(Settings settings)
{
  source->SaveSettings(settings);
}

Settings SettingsRepository::ReadSettings()
{
  return source->ReadSettings();
}
