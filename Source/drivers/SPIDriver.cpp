//
// Created by jetbrains on 2019-06-13.
//

#include "drivers/SPIDriver.h"

SPIDriver::SPIDriver(SPI_HandleTypeDef *hspi, bool dma)
{
  this->hspi = hspi;
  setDma(dma);
}

HAL_StatusTypeDef SPIDriver::Send(uint8_t addr, uint8_t *data, uint16_t size)
{
  return HAL_SPI_Transmit(this->hspi, data, size, HAL_MAX_DELAY);
}

HAL_StatusTypeDef SPIDriver::SendDma(uint8_t addr, uint8_t *data, uint16_t size)
{
  return HAL_SPI_Transmit_DMA(this->hspi, data, size);
}

HAL_StatusTypeDef SPIDriver::Receive(uint8_t addr, uint8_t *data, uint16_t size)
{
  return HAL_SPI_Receive(this->hspi, data, size, HAL_MAX_DELAY);
}

HAL_StatusTypeDef SPIDriver::ReceiveDma(uint8_t addr, uint8_t *data, uint16_t size)
{
  return HAL_SPI_Receive_DMA(this->hspi, data, size);
}

HAL_StatusTypeDef SPIDriver::SendReceive(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  return HAL_SPI_TransmitReceive(this->hspi, txdata, rxdata, size, HAL_MAX_DELAY);
}

HAL_StatusTypeDef SPIDriver::SendReceiveDma(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  return HAL_SPI_TransmitReceive_DMA(this->hspi, txdata, rxdata, size);
}

HAL_StatusTypeDef SPIDriver::Write(uint8_t addr, uint8_t *data, uint16_t size)
{
  Driver::Write(0, &addr, 1);
  return Driver::Write(0, data, size);
}

HAL_StatusTypeDef SPIDriver::Read(uint8_t addr, uint8_t *data, uint16_t size)
{
  Driver::Write(0, &addr, 1);
//  uint8_t *dummy = new uint8_t[size];
//  return Driver::WriteRead(0, dummy, data, size);
  return Driver::Read(0, data, size);
}

HAL_StatusTypeDef SPIDriver::WriteRead(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  Write(addr, txdata, size);
  return Read(addr, rxdata, size);
}

HAL_StatusTypeDef SPIDriver::Strobe(uint8_t *data, uint16_t size)
{
  return Driver::Strobe(data, size);
}
