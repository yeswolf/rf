//
// Created by jetbrains on 01.02.2020.
//

#include "SerialKeyboardInputSource.h"

EventType SerialKeyboardInputSource::acceptableType()
{

  return KEYBOARD;
}

Event *SerialKeyboardInputSource::getEvent()
{

  auto *const event = new KeyBoardEvent(getCommand() == "se" ? CLICK : NONE);
  return event;
}

const std::string &SerialKeyboardInputSource::getCommand() const
{

  return command;
}

void SerialKeyboardInputSource::setCommand(const std::string &command)
{

  SerialKeyboardInputSource::command = command;
}
