//
// Created by jetbrains on 14.06.2020.
//

#include "Globals_C.h"
int mode = RX;
uint32_t audioBuffer[DOUBLE_BUFFER_LENGTH] = {0};
uint8_t channel = 200;
uint16_t i2cOwnAddress = 14;
QueueHandle_t encoderQueue;
QueueHandle_t audioQueue;
QueueHandle_t usbQueue;
QueueHandle_t masterToSlaveRequestQueue;
QueueHandle_t slaveToMasterRequestQueue;
QueueHandle_t masterToSlaveResponseQueue;

TaskHandle_t i2cCommTask;
uint8_t i2cTaskRunning = true;
uint8_t i2cTaskExited = false;