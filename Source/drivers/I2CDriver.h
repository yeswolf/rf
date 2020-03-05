//
// Created by jetbrains on 03.03.2020.
//

#ifndef MARI_I2CDRIVER_H
#define MARI_I2CDRIVER_H

#include "drivers/common/ISignal.h"
#include "stm32f1xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif
class I2CDriver : public Signal {
private:
  I2C_HandleTypeDef* hi2c;
  uint16_t address;
public:
  I2CDriver(I2C_HandleTypeDef *hi2c, uint16_t address, bool dma);
  HAL_StatusTypeDef Send(uint16_t address, uint8_t *data, uint16_t size);
  HAL_StatusTypeDef Receive(uint16_t address, uint8_t *data, uint16_t size);
};
#ifdef __cplusplus
}
#endif
#endif //MARI_I2CDRIVER_H
