//
// Created by jetbrains on 07.03.2020.
//

#ifndef MARI_DRIVER_H
#define MARI_DRIVER_H
#include "ISignal.h"

#ifdef TESTS
  #include <fake_config.h>
#else
#include "stm32f1xx_hal.h"
#endif


#ifdef __cplusplus
extern "C" {
#endif
class Driver : public ISignal {
protected:
  virtual HAL_StatusTypeDef Send(uint8_t addr, uint8_t *data, uint16_t size);

  virtual HAL_StatusTypeDef SendDma(uint8_t addr, uint8_t *data, uint16_t size);

  virtual HAL_StatusTypeDef Receive(uint8_t addr, uint8_t *data, uint16_t size);

  virtual HAL_StatusTypeDef ReceiveDma(uint8_t addr, uint8_t *data, uint16_t size);

  virtual HAL_StatusTypeDef SendReceive(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size);

  virtual HAL_StatusTypeDef SendReceiveDma(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size);

public:

  virtual HAL_StatusTypeDef Write(uint8_t addr, uint8_t *data, uint16_t size);

  virtual HAL_StatusTypeDef Read(uint8_t addr, uint8_t *data, uint16_t size);

  virtual HAL_StatusTypeDef WriteRead(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size);

  virtual HAL_StatusTypeDef Strobe(uint8_t *data, uint16_t size);
};
#ifdef __cplusplus
}
#endif
#endif //MARI_DRIVER_H
