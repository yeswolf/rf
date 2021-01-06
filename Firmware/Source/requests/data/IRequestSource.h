//
// Created by jetbrains on 12/30/20.
//

#ifndef RF_IREQUESTSOURCE_H
#define RF_IREQUESTSOURCE_H
#include <settings/data/Settings.h>
#include <json/cJSON.h>
#include <functional>

class IRequestSource{
public:
  virtual void StartListen() = 0;

  virtual void StopListen() = 0;

  std::function<void()> OnGetSettings;

  std::function<void(cJSON*)> OnSaveSettings;

  virtual void SendSettings(cJSON* settings) = 0;
};
#endif //RF_IREQUESTSOURCE_H
