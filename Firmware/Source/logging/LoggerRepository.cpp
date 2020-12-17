//
// Created by jetbrains on 11/18/20.
//

#include "LoggerRepository.h"

LoggerRepository::LoggerRepository(IStringSource *source) : source(source)
{}

void LoggerRepository::log(std::string message)
{
  source->Write(message);
}
