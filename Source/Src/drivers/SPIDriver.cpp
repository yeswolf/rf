//
// Created by jetbrains on 2019-06-13.
//

#include "drivers/SPIDriver.h"

SPIDriver::SPIDriver(SPI_HandleTypeDef *hspi, bool dma)
{
  this->hspi = hspi;
  this->dma = dma;
}

HAL_StatusTypeDef SPIDriver::Send(uint8_t *data, uint16_t size)
{
  Start();
  HAL_StatusTypeDef result;
  if (this->dma) {
    result = HAL_SPI_Transmit_DMA(this->hspi, data, size);
    Wait();
  } else {
    result = HAL_SPI_Transmit(this->hspi, data, size, HAL_MAX_DELAY);
    Finish();
  }
  return result;
}

HAL_StatusTypeDef SPIDriver::SendReceive(uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  Start();
  HAL_StatusTypeDef result;
  if (this->dma) {
    result = HAL_SPI_TransmitReceive_DMA(this->hspi, txdata, rxdata, size);
    Wait();
  } else {
    result = HAL_SPI_TransmitReceive(this->hspi, txdata, rxdata, size, HAL_MAX_DELAY);
    Finish();
  }
  return result;
}

HAL_StatusTypeDef SPIDriver::Receive(uint8_t *data, uint16_t size)
{
  Start();
  HAL_StatusTypeDef result;
  if (this->dma) {
    result = HAL_SPI_Receive_DMA(this->hspi, data, size);
    Wait();
  } else {
    result = HAL_SPI_Receive(this->hspi, data, size, HAL_MAX_DELAY);
    Finish();
  }
  return result;
}

uint32_t SPIDriver::Finish()
{
  HAL_SPI_DMAStop(this->hspi);
  return Signal::Finish();
}
