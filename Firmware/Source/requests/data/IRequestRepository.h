//
// Created by jetbrains on 12/30/20.
//

#ifndef RF_IREQUESTREPOSITORY_H
#define RF_IREQUESTREPOSITORY_H

#include <settings/data/Settings.h>
#include <functional>
#include "IRequestSource.h"

class IRequestRepository {
public:
  IRequestSource *source;

  IRequestRepository(IRequestSource *source);

  std::function<void()> OnGetSettings;

  std::function<void(Settings)> OnSaveSettings;

  virtual void SendSettings(Settings settings) = 0;

  virtual void StartListen() = 0;

  virtual void StopListen() = 0;

};

#endif //RF_IREQUESTREPOSITORY_H
