//
// Created by jetbrains on 11/18/20.
//

#include <common/data/USARTSource.h>
#include <common/data/RTTSource.h>
#include <usart.h>
#include "Loggers.h"

LoggerRepository* Loggers::usartLogger = new LoggerRepository(new USARTSource(&huart2, false));
LoggerRepository* Loggers::rttLogger = new LoggerRepository(new RTTSource());

LoggerRepository* Loggers::main = rttLogger;
