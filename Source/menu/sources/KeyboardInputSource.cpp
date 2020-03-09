//
// Created by jetbrains on 20/07/2018.
//

#include "stm32f1xx_hal.h"
#include "menu/sources/KeyboardInputSource.h"

Event *KeyboardInputSource::getEvent() {
    GPIO_PinState result = this->pin->Value();
    KeyBoardEvent *const event = new KeyBoardEvent(result == GPIO_PIN_RESET ? KEYDOWN : KEYUP);
    if(this->lastEvent == nullptr || this->lastEvent->getKeyEventType() == event->getKeyEventType()){
        this->lastEvent = event;
        return new KeyBoardEvent(NONE);
    }
    this->lastEvent = event;
    return event;
}

KeyboardInputSource::KeyboardInputSource(GPIO_TypeDef *port, uint16_t pin)
{
  this->pin = new Gpio(port, pin);
  this->lastEvent = nullptr;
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
