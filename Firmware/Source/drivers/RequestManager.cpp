//
// Created by jetbrains on 7/15/20.
//

#include <cstring>
#include "RequestManager.h"
#include <common/Globals.h>
#include <usbd_cdc_if.h>

cJSON *RequestManager::CreateCommand(RequestCommand cmd, const char *payloadName, cJSON *payload)
{
  cJSON *result = cJSON_CreateObject();
  cJSON *cmdField = cJSON_CreateNumber(cmd);
  cJSON_AddItemToObject(result, "command", cmdField);
  if (payloadName != nullptr && payload != nullptr)
  {
    cJSON_AddItemToObject(result, payloadName, payload);
  }
  return result;
}

cJSON *RequestManager::CreateChangeDeviceAddressRequest(uint8_t newAddress)
{
  cJSON *address = cJSON_CreateNumber(newAddress);
  return CreateCommand(REQUEST_CHANGE_DEVICE_ADDRESS, "address", address);
}

cJSON *RequestManager::CreatePingRequest()
{
  cJSON *ping = cJSON_CreateString("ping");
  return CreateCommand(REQUEST_PING, "ping", ping);
}

cJSON *RequestManager::CreatePingResponse()
{
  cJSON *ping = cJSON_CreateString("pong");
  return CreateCommand(REQUEST_PING, "ping", ping);
}

cJSON *RequestManager::CreateSettingsRequest()
{
  return CreateCommand(REQUEST_GET_SETTINGS);
}

cJSON *RequestManager::CreateGetSettingsResponse()
{
  cJSON *devicesField = cJSON_CreateArray();
  cJSON *device = cJSON_CreateObject();
  cJSON_AddItemToObject(device, "n", cJSON_CreateString(settings.name.c_str()));
  cJSON_AddItemToObject(device, "m", cJSON_CreateBool(settings.mute));
  cJSON_AddItemToObject(device, "is", cJSON_CreateNumber(settings.inputSource));
  cJSON_AddItemToObject(device, "os", cJSON_CreateNumber(settings.outputSource));
  cJSON_AddItemToObject(device, "ig", cJSON_CreateNumber(settings.inputGain));
  cJSON_AddItemToObject(device, "iv", cJSON_CreateNumber(settings.inputVolume));
  cJSON_AddItemToObject(device, "ov", cJSON_CreateNumber(settings.outputVolume));
  cJSON_AddItemToObject(device, "d0", cJSON_CreateNumber(HAL_GetUIDw0()));
  cJSON_AddItemToObject(device, "d1", cJSON_CreateNumber(HAL_GetUIDw1()));
  cJSON_AddItemToObject(device, "d2", cJSON_CreateNumber(HAL_GetUIDw2()));
  cJSON_AddItemToObject(device, "t", cJSON_CreateString("master"));
  cJSON_AddItemToArray(devicesField, device);
  return CreateCommand(REQUEST_GET_SETTINGS, "devices", devicesField);
}

uint8_t RequestManager::SendRequest(cJSON *request, uint32_t timeout, BusId busId, bool slave, uint8_t addr)
{
  char *payload = cJSON_PrintUnformatted(request);
  strcat(payload, "\r\n");
  size_t length = strlen(payload);
  uint8_t result = HAL_OK;
  switch (busId)
  {
    case BUS_USB:
    {
      USBD_StatusTypeDef usbResult = (USBD_StatusTypeDef) CDC_Transmit_FS((uint8_t *) payload, length);
      switch (usbResult)
      {
        case USBD_OK:
          result = HAL_OK;
          break;
        case USBD_BUSY:
          result = HAL_BUSY;
          break;
        case USBD_FAIL:
          result = HAL_ERROR;
          break;
      }
    }
      break;
    case BUS_I2C:
    {
      uint8_t START = REQUEST_START;
      uint8_t END = REQUEST_END;
      uint32_t errors = 0;
      while ((slave ? devicesBus.SlaveSend(&START, 1, timeout) : devicesBus.MasterSend(addr, &START, 1, timeout)) != HAL_OK)
      {
        logger.log("deinit i2c2");
        HAL_I2C_DeInit(&hi2c2);
        HAL_Delay(10);
        MX_I2C2_Init();
        HAL_Delay(10);
      }
      while (HAL_I2C_GetState(&hi2c2) != HAL_I2C_STATE_READY)
      {}
      for (int i = 0; i < length; i++)
      {
        uint8_t character = payload[i];
        while ((slave ? devicesBus.SlaveSend(&character, 1, timeout) : devicesBus.MasterSend(addr, &character, 1, timeout)) != HAL_OK)
        {
          logger.log("deinit i2c2");
          HAL_I2C_DeInit(&hi2c2);
          HAL_Delay(10);
          MX_I2C2_Init();
          HAL_Delay(10);
        }
        while (HAL_I2C_GetState(&hi2c2) != HAL_I2C_STATE_READY)
        {
        }
        HAL_Delay(1);
      }
      while ((slave ? devicesBus.SlaveSend(&END, 1, timeout) : devicesBus.MasterSend(addr, &END, 1, timeout)) != HAL_OK)
      {
        logger.log("deinit i2c2");
        HAL_I2C_DeInit(&hi2c2);
        HAL_Delay(10);
        MX_I2C2_Init();
        HAL_Delay(10);
      }
      while (HAL_I2C_GetState(&hi2c2) != HAL_I2C_STATE_READY)
      {}
    }
      break;
  }
  delete[] payload;
  return result;
}

void RequestManager::SendRequestToQueue(cJSON *request, QueueHandle_t queue)
{
  char *string = cJSON_PrintUnformatted(request);
  size_t length = strlen(string);

  RequestResponseItem it;
  memset(it.buffer, 0, MAX_REQUEST_RESPONSE_LENGTH);
  memcpy(it.buffer, string, length);
  it.length = length;

  xQueueSend(queue, &it, portMAX_DELAY);
  delete string;

}

void RequestManager::SendMasterToSlaveRequest(cJSON *request)
{
  SendRequestToQueue(request, masterToSlaveRequestQueue);
}

void RequestManager::SendSlaveToMasterRequest(cJSON *request)
{
  SendRequestToQueue(request, slaveToMasterRequestQueue);
}

cJSON * RequestManager::GetResponseFromQueue(QueueHandle_t queue)
{
  RequestResponseItem response;
  if (xQueueReceive(queue, &response, portMAX_DELAY))
  {
    return cJSON_Parse(reinterpret_cast<const char *>(response.buffer));
  }
  return nullptr;
}

cJSON *RequestManager::GetMasterToSlaveResponse()
{
  return GetResponseFromQueue(masterToSlaveResponseQueue);
}

cJSON *RequestManager::GetSlaveToMasterResponse()
{
  return nullptr;
}
