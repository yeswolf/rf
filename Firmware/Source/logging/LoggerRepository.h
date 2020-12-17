//
// Created by jetbrains on 11/18/20.
//

#ifndef RF_LOGGERREPOSITORY_H
#define RF_LOGGERREPOSITORY_H

#include <common/data/IStringSource.h>

class LoggerRepository {
private:
  IStringSource* source;
public:
  void log(std::string mesage);

  LoggerRepository(IStringSource *source);
};

#endif //RF_LOGGERREPOSITORY_H
