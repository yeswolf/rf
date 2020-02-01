//
// Created by jetbrains on 01.02.2020.
//

#include "Logger.h"

Logger::Logger(UART_HandleTypeDef *uart) : uart(uart)
{}

void Logger::log(std::string message)
{
  message = message + std::string("\r\n");
  HAL_UART_Transmit(this->uart, (uint8_t *) message.c_str(), message.length(), HAL_MAX_DELAY);
}
