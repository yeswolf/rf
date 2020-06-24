//
// Created by jetbrains on 14.06.2020.
//

#include "Globals_C.h"
int mode = RX;
uint32_t audioBuffer[DOUBLE_BUFFER_LENGTH] = {0};
uint8_t channel = 200;

QueueHandle_t encoderQueue;
QueueHandle_t audioQueue;
QueueHandle_t usbQueue;