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
#include "task_i2c.h"
#include "FreeRTOS.h"

#define LENGTH 100
const uint8_t START = 138;
const uint8_t END = 137;

void RequestSendTask(void *params)
{
  uint8_t bufferSend[LENGTH] = {0};
  uint32_t bufferSendPosition = 0;
  uint8_t bufferReceive[LENGTH] = {0};
  uint32_t bufferReceivePosition = 0;
  std::string messageRequest = "{A                      ping                        }";
//  memcpy(bufferSend, messageRequest.c_str(), messageRequest.length());
  RequestResponseItem requestItem;
  RequestResponseItem responseItem;
  while (true)
  {
    HAL_StatusTypeDef result = HAL_UART_Transmit(&huart4, bufferSend + bufferSendPosition, 1, 1000);
    bufferSendPosition++;
    if (bufferSendPosition > LENGTH)
    {
      bufferSendPosition = 0;
      memset(bufferSend, 0, LENGTH);
      if (xQueueReceive(masterToSlaveRequestQueue, &requestItem, 1))
      {
//        logger.log("got new request");
        memcpy(bufferSend, &START, 1);
        memcpy(bufferSend + 1, requestItem.buffer, requestItem.length);
        memcpy(bufferSend + requestItem.length + 2, &END, 1);
      }
    }
    uint8_t character = 0;
    HAL_StatusTypeDef result1 = HAL_UART_Receive(&huart4, &character, 1, 1000);
    if (character == START)
    {
      bufferReceivePosition = 0;
    } else if (character == END || bufferReceivePosition > LENGTH)
    {
      const std::basic_string<char> &response = std::string(bufferReceive, bufferReceive + bufferReceivePosition);
      logger.log("1master receive: " + response);
      responseItem.buffer = bufferReceive;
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
  uint8_t master = 1;
  uint8_t bufferSend[LENGTH] = {0};
  uint32_t bufferSendPostion = 0;
  uint8_t bufferReceive[LENGTH] = {0};
  uint32_t bufferReceivePosition = 0;
  RequestResponseItem requestItem;
  while (true)
  {
    uint8_t character = 0;
    HAL_StatusTypeDef result1 = HAL_UART_Receive(&huart5, &character, 1, 1000);
    if (character == START)
    {
      bufferReceivePosition = 0;
    } else if (character == END || bufferReceivePosition > LENGTH)
    {
      const std::basic_string<char> &response = std::string(bufferReceive, bufferReceive + bufferReceivePosition);
//      if (response == "padabum"){
        RequestResponseItem it;
        it.buffer = (uint8_t *) "{A                      pong                        }";
        it.length = 53;
        xQueueSend(slaveToMasterRequestQueue, &it, portMAX_DELAY);
//      }
      logger.log("slave receive: " + response);
      bufferReceivePosition = 0;
    } else
    {
      bufferReceive[bufferReceivePosition] = character;
      bufferReceivePosition++;
    }
    HAL_StatusTypeDef result = HAL_UART_Transmit(&huart5, bufferSend + bufferSendPostion, 1, 1000);
//    logger.log("slave sent message");
    bufferSendPostion++;
    if (bufferSendPostion > LENGTH)
    {
      bufferSendPostion = 0;
      memset(bufferSend, 0, LENGTH);
      if (xQueueReceive(slaveToMasterRequestQueue, &requestItem, 1))
      {
        logger.log("got new request");
        memcpy(bufferSend, &START, 1);
        memcpy(bufferSend + 1, requestItem.buffer, requestItem.length);
        memcpy(bufferSend + requestItem.length + 2, &END, 1);
      }
    }
  }
}