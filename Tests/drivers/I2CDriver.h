//
// Created by jetbrains on 04.03.2020.
//

#ifndef MARI_I2CDRIVER_H
#define MARI_I2CDRIVER_H

#include <fake_config.h>

class I2CDriver {
public:
  uint16_t registers[160] = {0x00};
  I2CDriver(I2C_HandleTypeDef *hi2c, uint16_t address, bool dma);

  HAL_StatusTypeDef Send(uint16_t address, uint8_t *data, uint16_t size);

  HAL_StatusTypeDef Receive(uint16_t address, uint8_t *data, uint16_t size);
};

#endif //MARI_I2CDRIVER_H
