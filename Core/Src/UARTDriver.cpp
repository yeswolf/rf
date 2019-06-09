//
// Created by jetbrains on 1019-06-09.
//

#include "UARTDriver.h"

UARTDriver::UARTDriver() {}

UARTDriver::~UARTDriver() {

}

UARTDriver::UARTDriver(UART_HandleTypeDef *hurart) {
    this->huart = hurart;
}

uint8_t UARTDriver::receive(uint8_t *buf, size_t n) {
    memset(buf, 0xff, n);
    HAL_StatusTypeDef result = HAL_UART_Receive_DMA(this->huart, buf, n);
    xSemaphoreTake(xSema, 1);
    return 0; // Ok status
}

void UARTDriver::send(uint8_t *buf, size_t n) {
    HAL_StatusTypeDef result = HAL_UART_Transmit_DMA(this->huart, buf, n);
    xSemaphoreTake(xSema, 1);
}

void UARTDriver::dmaComplete() {
    xSemaphoreGiveFromISR(xSema, NULL);
}