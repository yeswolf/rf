//
// Created by jetbrains on 03.03.2020.
//

#ifndef DIGIRADIO_I2CSOURCE_H
#define DIGIRADIO_I2CSOURCE_H

#include <common/data/IByteSource.h>
#include "stm32f1xx_hal.h"

#define MAX_ERRORS_PER_REQUEST 100

#ifdef __cplusplus
extern "C" {
#endif
class I2CSource : public IByteSource {
public:
  I2CSource(I2C_HandleTypeDef *hi2c, uint16_t address, bool dma);

protected:
  HAL_StatusTypeDef Send(uint8_t *data, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY);

  HAL_StatusTypeDef SendDma(uint8_t *data, uint16_t size, uint8_t addr = 0);

  HAL_StatusTypeDef Receive(uint8_t *data, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY);

  HAL_StatusTypeDef ReceiveDma(uint8_t *data, uint16_t size, uint8_t addr = 0);

  HAL_StatusTypeDef SendReceive(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY);

  HAL_StatusTypeDef SendReceiveDma(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr = 0);

private:
  I2C_HandleTypeDef* hi2c;
  uint16_t address;
};
#ifdef __cplusplus
}
#endif
#endif //RF_I2CSOURCE_H
