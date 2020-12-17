//
// Created by jetbrains on 7/6/20.
//

#include <common/Globals_C.h>
#include <common/Globals.h>
#include <json/cJSON.h>
#include <usbd_cdc_if.h>
#include <task.h>
#include <logging/Loggers.h>
#include "task_i2c.h"
#include "FreeRTOS.h"

void I2CCommTask(void *params)
{
  LoggerRepository *logger = Loggers::main;
  while (i2cTaskRunning)
  {
    logger->log("i2c comm running");
    uint16_t command = 0;
    uint16_t length = 0;
    while (i2cTaskRunning && HAL_I2C_Slave_Receive(&hi2c2, (uint8_t *) &length, 2, 1000) != HAL_OK)
    {}
    logger->log("prepare for length: " + std::to_string(length));
    uint8_t *message = new uint8_t[length];
    while (i2cTaskRunning && HAL_I2C_Slave_Receive(&hi2c2, message, length, 1000) != HAL_OK)
    {
      logger->log("slave recv");
    }
    logger->log("got message: " + std::to_string(message[0]) + " of length " + std::to_string(length));
//    if (i2cTaskRunning)
//    {
//      i2cOwnAddress = message[0] << 1;
//      HAL_I2C_DeInit(&hi2c2);
//      logger->log("deinit i2c2");
//      MX_I2C2_Init();
//      logger->log("init i2c2 with addr " + std::to_string(hi2c2.Init.OwnAddress1));
//    }
    delete[] message;
  }
  logger->log("i2c task deleted");
  i2cTaskExited = true;
  vTaskDelete(i2cCommTask);
}