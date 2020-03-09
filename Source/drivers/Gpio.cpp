//
// Created by jetbrains on 01.02.2020.
//

#include "Gpio.h"

Gpio::Gpio(GPIO_TypeDef *port, uint16_t pin) : port(port), pin(pin)
{}

void Gpio::High()
{
  HAL_GPIO_WritePin(this->port, this->pin, GPIO_PIN_SET);
}

void Gpio::Low()
{
  HAL_GPIO_WritePin(this->port, this->pin, GPIO_PIN_RESET);
}

GPIO_PinState Gpio::Value()
{
  return HAL_GPIO_ReadPin(this->port, this->pin);
}
