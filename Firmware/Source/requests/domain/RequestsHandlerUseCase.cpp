//
// Created by jetbrains on 12/30/20.
//

#include "RequestsHandlerUseCase.h"

void RequestsHandlerUseCase::Invoke()
{
}

RequestsHandlerUseCase::RequestsHandlerUseCase(IRequestRepository *requestRepository) : requestRepository(
    requestRepository)
{
  requestRepository->OnGetSettings = [this](){
    OnGetSettings();
  };
  requestRepository->OnSaveSettings = [this](Settings settings){
    OnSaveSettings(settings);
  };
}

void RequestsHandlerUseCase::StartListen()
{
  requestRepository->StartListen();
}

void RequestsHandlerUseCase::StopListen()
{
  requestRepository->StopListen();
}

void RequestsHandlerUseCase::SendSettings(Settings settings)
{
  requestRepository->SendSettings(settings);
}
