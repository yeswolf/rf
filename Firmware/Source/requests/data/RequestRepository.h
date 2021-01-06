//
// Created by jetbrains on 12/30/20.
//

#ifndef RF_REQUESTREPOSITORY_H
#define RF_REQUESTREPOSITORY_H

#include <settings/data/Settings.h>
#include <functional>
#include "IRequestRepository.h"
#include "RequestSource.h"
#include "RequestMapper.h"

class RequestRepository: public IRequestRepository {
public:
  RequestRepository(RequestSource *source);

  void SendSettings(Settings settings) override;

  void StartListen() override;

  void StopListen() override;
};

#endif //RF_REQUESTREPOSITORY_H
