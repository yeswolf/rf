//
// Created by jetbrains on 12/30/20.
//

#ifndef RF_REQUESTSHANDLERUSECASE_H
#define RF_REQUESTSHANDLERUSECASE_H

#include <common/domain/IUseCase.h>
#include <requests/data/IRequestRepository.h>

class RequestsHandlerUseCase : public IUseCase {
private:
  IRequestRepository *requestRepository;
public:
  RequestsHandlerUseCase(IRequestRepository *requestRepository);

public:
  std::function<void()> OnGetSettings;

  std::function<void(Settings)> OnSaveSettings;

  void StartListen();

  void StopListen();

  void SendSettings(Settings settings);

  void Invoke() override;
};

#endif //RF_REQUESTSHANDLERUSECASE_H
