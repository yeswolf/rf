//
// Created by jetbrains on 01.02.2020.
//

#include "Gpio.h"

Gpio::Gpio(GPIO_TypeDef *port, uint16_t pin) : port(port), pin(pin)
{}

void Gpio::High()
{
}

void Gpio::Low()
{
}
