//
// Created by jetbrains on 7/5/20.
//

#include "FreeRTOS.h"
#include <common/Globals_C.h>
#include <common/Globals.h>
#include <json/cJSON.h>
#include <usbd_cdc_if.h>
#include <task.h>
#include "task_usb.h"

/* USER CODE BEGIN PRIVATE_FUNCTIONS_IMPLEMENTATION */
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
          logger.log("deleting slave i2c task...");
          i2cTaskRunning = false;
          logger.log("deleted slave i2c task.");
          uint16_t command = 8;
          uint16_t length = 1;
          uint16_t newAddress = 9;
          uint16_t newLength = 123;
          while (HAL_OK != HAL_I2C_Master_Transmit(&hi2c2, 7 << 1, (uint8_t *) &length, 2, HAL_MAX_DELAY))
          {
//            logger.log("sending length");
          }
          logger.log("length sent");
          while (HAL_OK != HAL_I2C_Master_Transmit(&hi2c2, 7 << 1, (uint8_t*)&newAddress, length, HAL_MAX_DELAY))
          {
//            logger.log("sending message");
          }
          logger.log("message sent");
          while (HAL_OK != HAL_I2C_Master_Transmit(&hi2c2, newAddress << 1, (uint8_t*)&newLength, 2, HAL_MAX_DELAY))
          {
//            logger.log("sending length to new address");
          }
          logger.log("new length sent");
        }
          break;
        case USB_DEINIT:
          logger.log("USB deinit");
          i2cTaskRunning = true;
          xTaskCreate(I2CCommTask, "I2CCommTask", configMINIMAL_STACK_SIZE * 3, NULL, configMAX_PRIORITIES - 1,
                      &i2cCommTask);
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