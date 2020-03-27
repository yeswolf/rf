//
// Created by jetbrains on 01.02.2020.
//

#include <drivers/common/fake_config.h>
#include <iostream>
#include "Logger.h"

Logger::Logger(UART_HandleTypeDef *uart) : uart(uart)
{}

void Logger::log(std::string message)
{
  message = message + std::string("\r\n");
  std::cout << message << std::endl;
}
