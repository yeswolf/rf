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

uint8_t RequestManager::SendRequest(cJSON *request, uint32_t timeout, BusId busId, bool slave, uint8_t addr)
{
  char *payload = cJSON_Print(request);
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

std::string RequestManager::GetResponse(uint32_t timeout, bool slave, uint8_t addr)
{
  uint16_t command = 0;
  uint8_t character = 0;
  uint8_t START = 137;
  uint8_t END = 138;
  uint32_t length = 0;
  uint32_t errors = 0;
  uint32_t MAX_ERRORS = 2;
  uint8_t message[MAX_I2C_PAYLOAD_LENGTH] = {0};
  uint32_t startCount = 0;
  while (true)
  {
    while ((slave ? devicesBus.SlaveReceive(&character, 1, timeout) : devicesBus.MasterReceive(addr, &character, 1, timeout)) != HAL_OK)
    {
      errors++;
      if (errors > MAX_ERRORS)
      {
        errors = 0;
        return "";
      }
    }
    while (HAL_I2C_GetState(&hi2c2) != HAL_I2C_STATE_READY)
    {
      logger.log("state not ready");
    }
    if (character == START)
    {
      length = 0;
      for (int j = 0; j < MAX_I2C_PAYLOAD_LENGTH; j++)
      {
        message[j] = 0;
      }
      logger.log("start");
      startCount++;
    } else if (character == END)
    {
      std::string result = std::string(message, message + length);
      logger.log("message: " + result);
      return result;
      startCount = 0;
    } else
    {
      startCount = 0;
      message[length] = character;
      length++;
    }
  }
}
