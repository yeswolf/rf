//
// Created by jetbrains on 2019-06-09.
//

#ifndef DIGIRADIO_UARTDRIVER_H
#define DIGIRADIO_UARTDRIVER_H

#include <FreeRTOS.h>
#include <string.h>
#include <semphr.h>
#include <queue.h>
#include "stm32f1xx_hal.h"


class UARTDriver {
public:
    UART_HandleTypeDef* huart;
    SemaphoreHandle_t xSema;

    virtual ~UARTDriver();
    UARTDriver();
    UARTDriver(UART_HandleTypeDef* huart);

    uint8_t receive(uint8_t* buf, size_t n);
    void send(uint8_t* buf, size_t n);
    void dmaComplete();


};


#endif //DIGIRADIO_UARTDRIVER_H
