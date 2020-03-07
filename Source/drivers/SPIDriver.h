//
// Created by jetbrains on 2019-06-13.
//

#ifndef DIGIRADIO_SPIDRIVER_H
#define DIGIRADIO_SPIDRIVER_H

#include "drivers/common/ISignal.h"
#include "stm32f1xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

class SPIDriver : public ISignal
{
private:
    SPI_HandleTypeDef *hspi;
public:
    SPIDriver(SPI_HandleTypeDef *hspi, bool dma);
    HAL_StatusTypeDef Send(uint8_t *data, uint16_t size);
    HAL_StatusTypeDef Receive(uint8_t *data, uint16_t size);
    HAL_StatusTypeDef SendReceive(uint8_t *txdata, uint8_t *rxdata, uint16_t size);
};

#ifdef __cplusplus
}
#endif

#endif //DIGIRADIO_SPIDRIVER_H
