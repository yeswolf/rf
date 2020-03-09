//
// Created by jetbrains on 20/07/2018.
//

#ifndef RADIO_KEYBOARDINPUTSOURCE_H
#define RADIO_KEYBOARDINPUTSOURCE_H

#include <drivers/Gpio.h>
#include "InputSource.h"

class KeyboardInputSource : public InputSource {
private:
    Gpio* pin;
public:
  Gpio *getPin() const;

  void setPin(Gpio *pin);

public:
    KeyboardInputSource(GPIO_TypeDef *port, uint16_t pin);

    Event *getEvent() override;

    EventType acceptableType() override;

    KeyBoardEvent *lastEvent;
};


#endif //RADIO_KEYBOARDINPUTSOURCE_H
