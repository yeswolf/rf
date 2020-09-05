//
// Created by jetbrains on 01.02.2020.
//

#ifndef RF_LOGGER_H
#define RF_LOGGER_H

#include <string>
#include "stm32f1xx_hal.h"
#ifdef __cplusplus
extern "C" {
#endif
class Logger {
private:
  UART_HandleTypeDef* uart;
public:
  Logger(UART_HandleTypeDef *uart);

  void log(std::string message);
};
#ifdef __cplusplus
}
#endif
#endif //RF_LOGGER_H
