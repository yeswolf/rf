//
// Created by jetbrains on 20/07/2018.
//

#include "stm32f1xx_hal.h"
#include "menu/sources/KeyboardInputSource.h"

KeyboardInputSource::KeyboardInputSource(GPIO_TypeDef *port, uint16_t pin)
{
  this->pin = new Gpio(port, pin);
}

EventType KeyboardInputSource::acceptableType() {
    return KEYBOARD;
}

Gpio *KeyboardInputSource::getPin() const
{
  return pin;
}

void KeyboardInputSource::setPin(Gpio *pin)
{
  KeyboardInputSource::pin = pin;
}

void KeyboardInputSource::event(Event *event)
{
  GPIO_PinState result = this->pin->Value();
  event->setType(KEYBOARD);
  event->setKey(result == GPIO_PIN_RESET ? KEYDOWN : KEYUP);
  if(this->lastEvent.getKey() == NONE || this->lastEvent.getKey() == event->getKey()){
    this->lastEvent = *event;
    return event->setKey(NONE);
  }
  this->lastEvent = *event;
}
