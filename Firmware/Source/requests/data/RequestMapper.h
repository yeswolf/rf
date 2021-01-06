//
// Created by jetbrains on 12/30/20.
//

#ifndef RF_REQUESTMAPPER_H
#define RF_REQUESTMAPPER_H

#include <json/cJSON.h>
#include <settings/data/Settings.h>

class RequestMapper {
public:

  static cJSON* settingsToJSON(Settings settings);

  static Settings jsonToSettings(cJSON *json);
};

#endif //RF_REQUESTMAPPER_H
