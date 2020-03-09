//
// Created by jetbrains on 01.02.2020.
//

#include "Gpio.h"
#include <iostream>
#include <iomanip>

using namespace std;
Gpio::Gpio(GPIO_TypeDef *port, uint16_t pin) : port(port), pin(pin)
{
  this->value = false;
}

void Gpio::High()
{
  value = true;
  std::cout << "pin " << this->port << this->pin << " set to " << 1 << std::endl;
}

void Gpio::Low()
{
  value = false;
  std::cout << "pin " << this->port << this->pin << " set to " << 0 << std::endl;
}
GPIO_PinState Gpio::Value()
{
  return this->value ? GPIO_PIN_SET : GPIO_PIN_RESET;
}