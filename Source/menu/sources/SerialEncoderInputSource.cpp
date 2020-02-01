//
// Created by jetbrains on 01.02.2020.
//

#include "SerialEncoderInputSource.h"

EventType SerialEncoderInputSource::acceptableType()
{
  return ENCODER;
}

Event *SerialEncoderInputSource::getEvent()
{
  const EncoderEventType type = this->getCommand() == "up" ? BACKWARD : FORWARD;
  return new EncoderEvent(type);
}

const std::string &SerialEncoderInputSource::getCommand() const
{
  return command;
}

void SerialEncoderInputSource::setCommand(const std::string &command)
{

  SerialEncoderInputSource::command = command;
}
