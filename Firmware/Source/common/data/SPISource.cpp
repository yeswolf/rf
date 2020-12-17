//
// Created by jetbrains on 2019-06-13.
//

#include "SPISource.h"

SPISource::SPISource(SPI_HandleTypeDef *hspi, bool dma): IByteSource(dma), hspi(hspi)
{
}

HAL_StatusTypeDef SPISource::Send(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  return HAL_SPI_Transmit(this->hspi, data, size, timeout);
}

HAL_StatusTypeDef SPISource::SendDma(uint8_t *data, uint16_t size, uint8_t addr)
{
  return HAL_SPI_Transmit_DMA(this->hspi, data, size);
}

HAL_StatusTypeDef SPISource::Receive(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  return HAL_SPI_Receive(this->hspi, data, size, HAL_MAX_DELAY);
}

HAL_StatusTypeDef SPISource::ReceiveDma(uint8_t *data, uint16_t size, uint8_t addr)
{
  return HAL_SPI_Receive_DMA(this->hspi, data, size);
}

HAL_StatusTypeDef SPISource::SendReceive(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr, uint32_t timeout)
{
  return HAL_SPI_TransmitReceive(this->hspi, txdata, rxdata, size, HAL_MAX_DELAY);
}

HAL_StatusTypeDef SPISource::SendReceiveDma(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr)
{
  return HAL_SPI_TransmitReceive_DMA(this->hspi, txdata, rxdata, size);
}

HAL_StatusTypeDef SPISource::Write(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  IByteSource::Write(&addr, 1, 0, timeout);
  return IByteSource::Write(data, size, 0, timeout);
}

HAL_StatusTypeDef SPISource::Read(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  IByteSource::Write(&addr, 1, 0, timeout);
  return IByteSource::Read(data, size, 0 , timeout);
}

HAL_StatusTypeDef SPISource::WriteRead(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr, uint32_t timeout)
{
  Write(txdata, size,addr, timeout);
  return Read(rxdata, size,addr, timeout);
}

HAL_StatusTypeDef SPISource::Strobe(uint8_t *data, uint16_t size, uint32_t timeout)
{
  return IByteSource::Strobe(data, size, timeout);
}
