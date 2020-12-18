//
// Created by jetbrains on 11/18/20.
//

#ifndef RF_LOGGERS_H
#define RF_LOGGERS_H

#include "LoggerRepository.h"

class Loggers {
private:
  static LoggerRepository* usartLogger;
  static LoggerRepository* rttLogger;
public:
  static LoggerRepository* main;
};

#endif //RF_LOGGERS_H
