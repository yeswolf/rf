//
// Created by jetbrains on 04.03.2020.
//

#ifndef RF_I2CSOURCE_H
#define RF_I2CSOURCE_H

#include <common/data/IByteSource.h>


class I2CSource: public IByteSource {
private:
  I2C_HandleTypeDef* hi2c;
  uint16_t address;
public:
  uint16_t registers[512][512] = {0x00};
  I2CSource(I2C_HandleTypeDef *hi2c, uint16_t address, bool dma);
protected:
  HAL_StatusTypeDef Send(uint8_t *data, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY);

  HAL_StatusTypeDef SendDma(uint8_t *data, uint16_t size, uint8_t addr = 0);

  HAL_StatusTypeDef Receive(uint8_t *data, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY);

  HAL_StatusTypeDef ReceiveDma(uint8_t *data, uint16_t size, uint8_t addr = 0);

  HAL_StatusTypeDef SendReceive(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY);

  HAL_StatusTypeDef SendReceiveDma(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr = 0);

};

#endif //RF_I2CSOURCE_H
