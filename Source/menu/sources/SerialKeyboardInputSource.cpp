//
// Created by jetbrains on 01.02.2020.
//

#include "SerialKeyboardInputSource.h"

EventType SerialKeyboardInputSource::acceptableType()
{

  return KEYBOARD;
}

const std::string &SerialKeyboardInputSource::getCommand() const
{

  return command;
}

void SerialKeyboardInputSource::setCommand(const std::string &command)
{

  SerialKeyboardInputSource::command = command;
}

void SerialKeyboardInputSource::event(Event *event)
{
  if (command == "")
  {
    return;
  }
  event->setType(KEYBOARD);
  event->setKey(getCommand() == "se" ? CLICK : NONE);
}
