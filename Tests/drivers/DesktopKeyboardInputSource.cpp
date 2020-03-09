//
// Created by jetbrains on 09.03.2020.
//

#include "DesktopKeyboardInputSource.h"
Event *DesktopKeyboardInputSource::getEvent() {
  switch (lastCode){
    case SDL_SCANCODE_RETURN:
    {
      return new KeyBoardEvent(CLICK);
    }
      break;
    case SDL_SCANCODE_DOWN:
      return new EncoderEvent(FORWARD);
      break;
    case SDL_SCANCODE_UP:
      return new EncoderEvent(BACKWARD);
      break;
  }
}

DesktopKeyboardInputSource::DesktopKeyboardInputSource() {
  this->eventType = IDLE;
}

EventType DesktopKeyboardInputSource::acceptableType() {
  return ENCODER;
}