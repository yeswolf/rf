//
// Created by jetbrains on 09.03.2020.
//

#include "DesktopKeyboardInputSource.h"
Event *DesktopKeyboardInputSource::getEvent() {
  switch (lastCode){
    case SDL_SCANCODE_RETURN:
      return new KeyBoardEvent(CLICK);
    case SDL_SCANCODE_DOWN:
      return new EncoderEvent(FORWARD);
    case SDL_SCANCODE_UP:
      return new EncoderEvent(BACKWARD);
  }
}

DesktopKeyboardInputSource::DesktopKeyboardInputSource() {
  this->eventType = IDLE;
}

EventType DesktopKeyboardInputSource::acceptableType() {
  return ENCODER;
}