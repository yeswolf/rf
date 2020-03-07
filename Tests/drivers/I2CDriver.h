//
// Created by jetbrains on 04.03.2020.
//

#ifndef MARI_I2CDRIVER_H
#define MARI_I2CDRIVER_H

#include <fake_config.h>
#include <Driver.h>

class I2CDriver: public Driver {
public:
  uint16_t registers[0x8f] = {0x00};
  I2CDriver(I2C_HandleTypeDef *hi2c, uint16_t address, bool dma);

protected:
  HAL_StatusTypeDef Send(uint8_t addr, uint8_t *data, uint16_t size) ;

  HAL_StatusTypeDef SendDma(uint8_t addr, uint8_t *data, uint16_t size);

  HAL_StatusTypeDef Receive(uint8_t addr, uint8_t *data, uint16_t size);

  HAL_StatusTypeDef ReceiveDma(uint8_t addr, uint8_t *data, uint16_t size);

  HAL_StatusTypeDef SendReceive(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size);

  HAL_StatusTypeDef SendReceiveDma(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size);

};

#endif //MARI_I2CDRIVER_H
