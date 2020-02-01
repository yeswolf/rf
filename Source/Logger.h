//
// Created by jetbrains on 01.02.2020.
//

#ifndef MARI_LOGGER_H
#define MARI_LOGGER_H

#include <string>
#include "stm32f1xx_hal.h"

class Logger {
private:
  UART_HandleTypeDef* uart;
public:
  Logger(UART_HandleTypeDef *uart);

  void log(std::string message);
};

#endif //MARI_LOGGER_H
