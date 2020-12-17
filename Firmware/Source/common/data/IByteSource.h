//
// Created by jetbrains on 07.03.2020.
//

#ifndef RF_IBYTESOURCE_H
#define RF_IBYTESOURCE_H
#include "IDMASource.h"

#ifdef TESTS
  #include <fake_config.h>
#else
#include "stm32f1xx_hal.h"
#endif


#ifdef __cplusplus
extern "C" {
#endif
class IByteSource : public IDMASource {
protected:
  virtual HAL_StatusTypeDef Send(uint8_t *data, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY) = 0;

  virtual HAL_StatusTypeDef SendDma(uint8_t *data, uint16_t size, uint8_t addr = 0) = 0;

  virtual HAL_StatusTypeDef Receive(uint8_t *data, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY) = 0;

  virtual HAL_StatusTypeDef ReceiveDma(uint8_t *data, uint16_t size, uint8_t addr = 0) = 0;

  virtual HAL_StatusTypeDef SendReceive(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY) = 0;

  virtual HAL_StatusTypeDef SendReceiveDma(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr = 0) = 0;

public:
  IByteSource(bool dma);

  virtual HAL_StatusTypeDef Write(uint8_t *data, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY);

  virtual HAL_StatusTypeDef Read(uint8_t *data, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY);

  virtual HAL_StatusTypeDef WriteRead(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr = 0, uint32_t timeout = HAL_MAX_DELAY);

  virtual HAL_StatusTypeDef Strobe(uint8_t *data, uint16_t size, uint32_t timeout = HAL_MAX_DELAY);
};
#ifdef __cplusplus
}
#endif
#endif //RF_IBYTESOURCE_H
