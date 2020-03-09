//
// Created by jetbrains on 01.02.2020.
//

#ifndef MARI_GPIO_H
#define MARI_GPIO_H
#ifdef TESTS
  #include <fake_config.h>
#else
#include "stm32f1xx_hal.h"
#endif


#ifdef __cplusplus
extern "C" {
#endif
class Gpio {
private:
  GPIO_TypeDef *port;
  uint16_t pin;
  bool value;

public:
  Gpio(GPIO_TypeDef *port, uint16_t pin);

  void High();

  void Low();

  GPIO_PinState Value();
};
#ifdef __cplusplus
}
#endif
#endif //MARI_GPIO_H
