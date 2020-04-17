//
// Created by jetbrains on 09.03.2020.
//

#include "DesktopKeyboardInputSource.h"

DesktopKeyboardInputSource::DesktopKeyboardInputSource()
{
  this->eventType = IDLE;
}

EventType DesktopKeyboardInputSource::acceptableType()
{
  return ENCODER;
}

void DesktopKeyboardInputSource::event(Event *event)
{
  SDL_Scancode lastCode = lastEvent.key.keysym.scancode;
  switch (lastCode)
  {
    case SDL_SCANCODE_RETURN:
    {
      event->setType(KEYBOARD);
      event->setKey(CLICK);
    }
      break;
    case SDL_SCANCODE_DOWN:
    {
      event->setType(ENCODER);
      event->setDirection(FORWARD);
    }
      break;
    case SDL_SCANCODE_UP:
    {
      event->setType(ENCODER);
      event->setDirection(BACKWARD);
    }
      break;
  }
  switch (lastEvent.type)
  {
    case SDL_MOUSEWHEEL:
    {
      bool up = lastEvent.wheel.y > 0;
      if (up)
      {
        event->setType(ENCODER);
        event->setDirection(BACKWARD);

      }else{
        event->setType(ENCODER);
        event->setDirection(FORWARD);
      }
    }
    break;
  }
}
