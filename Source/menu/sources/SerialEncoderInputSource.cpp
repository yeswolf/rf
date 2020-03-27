//
// Created by jetbrains on 01.02.2020.
//

#include "SerialEncoderInputSource.h"

EventType SerialEncoderInputSource::acceptableType()
{
  return ENCODER;
}

const std::string &SerialEncoderInputSource::getCommand() const
{
  return command;
}

void SerialEncoderInputSource::setCommand(const std::string &command)
{

  SerialEncoderInputSource::command = command;
}

void SerialEncoderInputSource::event(Event *event)
{
  if (command == "")
  {
    return;
  }
  const EncoderEventType direction = this->getCommand() == "up" ? BACKWARD : FORWARD;
  event->setType(ENCODER);
  event->setDirection(direction);
}
