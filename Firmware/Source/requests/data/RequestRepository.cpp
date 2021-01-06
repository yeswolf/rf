//
// Created by jetbrains on 12/30/20.
//

#include "RequestRepository.h"

void RequestRepository::SendSettings(Settings settings)
{
  cJSON *json = RequestMapper::settingsToJSON(settings);
  source->SendSettings(json);
  cJSON_Delete(json);
}

RequestRepository::RequestRepository(RequestSource *source) : IRequestRepository(source)
{
  source->OnSaveSettings = [this](cJSON* json){
    OnSaveSettings(RequestMapper::jsonToSettings(json));
  };

  source->OnGetSettings = [this]() {
    OnGetSettings();
  };
}

void RequestRepository::StartListen()
{
  source->StartListen();
}

void RequestRepository::StopListen()
{
  source->StopListen();
}
