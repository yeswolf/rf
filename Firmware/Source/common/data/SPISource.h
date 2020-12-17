//
// Created by jetbrains on 2019-06-13.
//

#ifndef DIGIRADIO_SPIDRIVER_H
#define DIGIRADIO_SPIDRIVER_H

#include <common/data/IByteSource.h>
#include "common/data/IDMASource.h"
#include "stm32f1xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif
class SPISource : public IByteSource {
private:
  SPI_HandleTypeDef *hspi;
public:
  SPISource(SPI_HandleTypeDef *hspi, bool dma);

  HAL_StatusTypeDef Write(uint8_t *data, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY) override;

  HAL_StatusTypeDef Read(uint8_t *data, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY) override;

  HAL_StatusTypeDef WriteRead(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY) override;

  HAL_StatusTypeDef Strobe(uint8_t *data, uint16_t size, uint32_t timeout = HAL_MAX_DELAY) override;

protected:
  HAL_StatusTypeDef Send(uint8_t *data, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY) override;

  HAL_StatusTypeDef SendDma(uint8_t *data, uint16_t size, uint8_t addr = 0) override;

  HAL_StatusTypeDef Receive(uint8_t *data, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY) override;

  HAL_StatusTypeDef ReceiveDma(uint8_t *data, uint16_t size, uint8_t addr = 0) override;

  HAL_StatusTypeDef SendReceive(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY) override;

  HAL_StatusTypeDef SendReceiveDma(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr = 0) override;


};
#ifdef __cplusplus
}
#endif
#endif //DIGIRADIO_SPIDRIVER_H
