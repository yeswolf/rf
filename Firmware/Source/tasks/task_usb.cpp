//
// Created by jetbrains on 7/5/20.
//

#include "FreeRTOS.h"
#include <common/Globals_C.h>
#include <common/Globals.h>
#include <json/cJSON.h>
#include <usbd_cdc_if.h>
#include <task.h>
#include <drivers/RequestManager.h>
#include "task_usb.h"
#include <drivers/common/hal_config.h>
#include <usart.h>

void UsbTask(void *params)
{
  while (pdTRUE)
  {
    UsbItem item;
    if (xQueueReceive(usbQueue, &item, portMAX_DELAY))
    {
      switch (item.id)
      {
        case USB_INIT:
        {
          logger.log("USB init");
          RequestResponseItem it;
          it.buffer = (uint8_t *) "padabum";
          it.length = 7;
          while (true)
          {
            xQueueSend(masterToSlaveRequestQueue, &it, portMAX_DELAY);
            RequestResponseItem resp;
            if (xQueueReceive(masterToSlaveResponseQueue, &resp, portMAX_DELAY))
            {
              const std::basic_string<char> &response = std::string(resp.buffer,
                                                                    resp.buffer + resp.length);
              logger.log("master receive: " + response);
            }
          }
          //uart4 is out, uart5 is in
        }
          break;
        case USB_DEINIT:
          logger.log("USB deinit");
          break;
        case USB_RECV:
        {
          cJSON *commandJSON = cJSON_ParseWithLength((char *) item.buffer, item.length);
          cJSON *cmdJSON = cJSON_GetObjectItemCaseSensitive(commandJSON, "command");
          std::string command = std::string(cmdJSON->valuestring);
          logger.log(std::string(item.buffer, item.buffer + item.length));
          if (command == "getSettings")
          {
            cJSON *response = cJSON_CreateObject();

            cJSON *commandField = cJSON_CreateString(command.c_str());
            cJSON_AddItemToObject(response, "command", commandField);
            cJSON *devicesField = cJSON_CreateArray();
            cJSON *device = cJSON_CreateObject();
            cJSON_AddItemToObject(device, "name", cJSON_CreateString(settings.name.c_str()));
            cJSON_AddItemToObject(device, "mute", cJSON_CreateBool(settings.mute));
            cJSON_AddItemToObject(device, "inputSource", cJSON_CreateNumber(settings.inputSource));
            cJSON_AddItemToObject(device, "outputSource", cJSON_CreateNumber(settings.outputSource));
            cJSON_AddItemToObject(device, "outputSource", cJSON_CreateNumber(settings.outputSource));
            cJSON_AddItemToObject(device, "inputGain", cJSON_CreateNumber(settings.inputGain));
            cJSON_AddItemToObject(device, "inputVolume", cJSON_CreateNumber(settings.inputVolume));
            cJSON_AddItemToObject(device, "outputVolume", cJSON_CreateNumber(settings.outputVolume));
            cJSON_AddItemToObject(device, "deviceId0", cJSON_CreateNumber(HAL_GetUIDw0()));
            cJSON_AddItemToObject(device, "deviceId1", cJSON_CreateNumber(HAL_GetUIDw1()));
            cJSON_AddItemToObject(device, "deviceId2", cJSON_CreateNumber(HAL_GetUIDw2()));
            cJSON_AddItemToObject(device, "type", cJSON_CreateString("master"));
            cJSON_AddItemToArray(devicesField, device);
            cJSON_AddItemToObject(response, "devices", devicesField);
            char *string = cJSON_Print(response);
            strcat(string, "\r\n");
            uint8_t result = CDC_Transmit_FS((uint8_t *) string, strlen(string));
            delete string;
            cJSON_Delete(response);
          }
          cJSON_Delete(commandJSON);
        }
          break;
      }
    }
  }

}