//
// Created by jetbrains on 7/6/20.
//

#include <common/Globals_C.h>
#include <common/Globals.h>
#include <json/cJSON.h>
#include <usbd_cdc_if.h>
#include <task.h>
#include <drivers/RequestManager.h>
#include <drivers/i2c_err.h>
#include <usart.h>
#include "task_comm.h"
#include "FreeRTOS.h"

const uint8_t START = 138;
const uint8_t END = 137;
#define TIMEOUT 100

void RequestSendTask(void *params)
{
  uint8_t bufferSend[MAX_REQUEST_RESPONSE_LENGTH] = {0};
  uint32_t bufferSendPosition = 0;
  uint8_t bufferReceive[MAX_REQUEST_RESPONSE_LENGTH] = {0};
  uint32_t bufferReceivePosition = 0;
  RequestResponseItem requestItem;
  while (true)
  {
    HAL_StatusTypeDef transmitResult = HAL_UART_Transmit(&huart4, bufferSend + bufferSendPosition, 1, TIMEOUT);
    bufferSendPosition++;
    if (bufferSendPosition > MAX_REQUEST_RESPONSE_LENGTH)
    {
      bufferSendPosition = 0;
      memset(bufferSend, 0, MAX_REQUEST_RESPONSE_LENGTH);
      if (xQueueReceive(masterToSlaveRequestQueue, &requestItem, 1))
      {
        memcpy(bufferSend, &START, 1);
        memcpy(bufferSend + 1, requestItem.buffer, requestItem.length);
        memcpy(bufferSend + requestItem.length + 2, &END, 1);
      }
    }
    uint8_t character = 0;
    HAL_StatusTypeDef receiveResult = HAL_UART_Receive(&huart4, &character, 1, TIMEOUT);
    if (character == START)
    {
      bufferReceivePosition = 0;
    } else if (character == END || bufferReceivePosition > MAX_REQUEST_RESPONSE_LENGTH)
    {
      RequestResponseItem responseItem;
      memset(responseItem.buffer, 0, MAX_REQUEST_RESPONSE_LENGTH);
      memcpy(responseItem.buffer, bufferReceive, MAX_REQUEST_RESPONSE_LENGTH);
      responseItem.length = bufferReceivePosition;
      xQueueSend(masterToSlaveResponseQueue, &responseItem, portMAX_DELAY);
      bufferReceivePosition = 0;
    } else
    {
      bufferReceive[bufferReceivePosition] = character;
      bufferReceivePosition++;
    }
  }
}

void RequestReceiveTask(void *params)
{
  uint8_t bufferSend[MAX_REQUEST_RESPONSE_LENGTH] = {0};
  uint32_t bufferSendPostion = 0;
  uint8_t bufferReceive[MAX_REQUEST_RESPONSE_LENGTH] = {0};
  uint32_t bufferReceivePosition = 0;
  uint32_t requestCount = 0;
  RequestResponseItem requestItem;
  while (true)
  {
    uint8_t character = 0;
    HAL_StatusTypeDef receiveResult = HAL_UART_Receive(&huart5, &character, 1, TIMEOUT);
    if (character == START)
    {
      bufferReceivePosition = 0;
    } else if (character == END || bufferReceivePosition > MAX_REQUEST_RESPONSE_LENGTH)
    {
      //Here we handle requests from master into slave and redirect/reply if needed
      cJSON *request = cJSON_Parse(reinterpret_cast<const char *>(bufferReceive));
      if (request != nullptr)
      {
        uint32_t cmd = cJSON_GetNumberValue(cJSON_GetObjectItem(request, "command"));
        if (cmd == REQUEST_PING){
          cJSON *reponse = RequestManager::CreatePingResponse();
          RequestManager::SendSlaveToMasterRequest(reponse);
          cJSON_Delete(reponse);
        } else if (cmd == REQUEST_GET_SETTINGS)
        {
          cJSON* response = RequestManager::CreateGetSettingsResponse();
          RequestManager::SendSlaveToMasterRequest(response);
          cJSON_Delete(response);
        }
        cJSON_Delete(request);
      }
      char *string = cJSON_PrintUnformatted(request);
      logger.log("#" + std::to_string(requestCount) + " slave receive: " + std::string(string));
      delete string;
      requestCount++;
      bufferReceivePosition = 0;
    } else
    {
      bufferReceive[bufferReceivePosition] = character;
      bufferReceivePosition++;
    }
    HAL_StatusTypeDef transmitResult = HAL_UART_Transmit(&huart5, bufferSend + bufferSendPostion, 1, TIMEOUT);
    bufferSendPostion++;
    if (bufferSendPostion > MAX_REQUEST_RESPONSE_LENGTH)
    {
      bufferSendPostion = 0;
      memset(bufferSend, 0, MAX_REQUEST_RESPONSE_LENGTH);
      if (xQueueReceive(slaveToMasterRequestQueue, &requestItem, 1))
      {
        memcpy(bufferSend, &START, 1);
        memcpy(bufferSend + 1, requestItem.buffer, requestItem.length);
        memcpy(bufferSend + requestItem.length + 2, &END, 1);
      }
    }
  }
}