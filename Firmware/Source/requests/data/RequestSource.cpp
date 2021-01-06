//
// Created by jetbrains on 12/28/20.
//

#include <cstring>
#include <logging/LoggerRepository.h>
#include <logging/Loggers.h>
#include "RequestSource.h"
#include "RequestConstants.h"

RequestSource::RequestSource(USBSource *source) : usbSource(source)
{
  usbSource->Updates->OnReceive = [this](UsbItem item) {
    LoggerRepository *logger = Loggers::main;
    switch (item.id)
    {
      case USB_INIT:
      {
        logger->log("USB init");
      }
        break;
      case USB_DEINIT:
        logger->log("USB deinit");
        break;
      case USB_RECV:
      {
        cJSON *payloadJSON = cJSON_ParseWithLength((char *) item.buffer, item.length);
        cJSON *commandJSON = cJSON_GetObjectItemCaseSensitive(payloadJSON, JF_COMMAND);
        std::string command = std::string(commandJSON->valuestring, commandJSON->valuestring + strlen(commandJSON->valuestring));
        logger->log(std::string(item.buffer, item.buffer + item.length));
        if (command == CMD_GET_SETTINGS)
        {
          OnGetSettings();
        } else if (command == CMD_SAVE_SETTINGS)
        {
          OnSaveSettings(payloadJSON);
        }
        cJSON_Delete(payloadJSON);
      }
        break;
    }
  };
}

void RequestSource::SendSettings(cJSON* settings)
{
  char *string = cJSON_Print(settings);
  strcat(string, "\r\n");
  usbSource->Write((uint8_t*)string, strlen(string));
  delete string;
}

void RequestSource::StartListen()
{
  usbSource->StartListen();
}

void RequestSource::StopListen()
{
  usbSource->StopListen();
}
