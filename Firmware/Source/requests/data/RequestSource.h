//
// Created by jetbrains on 12/28/20.
//

#ifndef RF_REQUESTSOURCE_H
#define RF_REQUESTSOURCE_H

#include <usb/data/USBSource.h>
#include <settings/data/Settings.h>
#include <json/cJSON.h>
#include "IRequestSource.h"

class RequestSource: public IRequestSource {
private:
  USBSource* usbSource;
public:
  RequestSource(USBSource *source);

  void StartListen() override;

  void StopListen() override;

  std::function<void()> OnGetSettings;

  std::function<void(cJSON*)> OnSaveSettings;

  void SendSettings(cJSON* settings) override;
};

#endif //RF_REQUESTSOURCE_H
