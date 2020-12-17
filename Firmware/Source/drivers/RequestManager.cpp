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

uint8_t RequestManager::SendRequest(cJSON *request, uint32_t timeout, BusId busId, uint8_t addr)
{
  char *payload = cJSON_Print(request);
  strcat(payload, "\r\n");
  size_t length = strlen(payload);
  uint8_t result = HAL_OK;
  switch (busId)
  {
    case BUS_USB:
    {
      USBD_StatusTypeDef usbResult = (USBD_StatusTypeDef)CDC_Transmit_FS((uint8_t *) payload, length);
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
//      result = devicesBus.MasterSend(addr, (uint8_t *) &length, 2, timeout);
//      if (result != HAL_OK)
//      {
//        return result;
//      }
//      result = devicesBus.MasterSend(addr, (uint8_t *) payload, length, timeout);
//      if (result != HAL_OK)
//      {
//        return result;
//      }
    }
      break;
  }
  delete[] payload;
  return result;
}
