//
// Created by jetbrains on 03.03.2020.
//

#include "I2CSource.h"

I2CSource::I2CSource(I2C_HandleTypeDef *hi2c, uint16_t address, bool dma) : IByteSource(dma), hi2c(hi2c),
                                                                            address(address)
{
  setDma(dma);
}

HAL_StatusTypeDef I2CSource::Send(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  return HAL_I2C_Mem_Write(this->hi2c, this->address, addr, I2C_MEMADD_SIZE_8BIT, data, size, timeout);
}

HAL_StatusTypeDef I2CSource::SendDma(uint8_t *data, uint16_t size, uint8_t addr)
{
  return HAL_I2C_Mem_Write_DMA(this->hi2c, this->address, addr, I2C_MEMADD_SIZE_8BIT, data, size);
}

HAL_StatusTypeDef I2CSource::Receive(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  return HAL_I2C_Mem_Read(this->hi2c, this->address, addr, I2C_MEMADD_SIZE_8BIT, data, size, timeout);
}

HAL_StatusTypeDef I2CSource::ReceiveDma(uint8_t *data, uint16_t size, uint8_t addr)
{
  return HAL_I2C_Mem_Read_DMA(this->hi2c, this->address, addr, I2C_MEMADD_SIZE_8BIT, data, size);
}

HAL_StatusTypeDef I2CSource::SendReceive(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr, uint32_t timeout)
{ return HAL_BUSY; }

HAL_StatusTypeDef I2CSource::SendReceiveDma(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr)
{ return HAL_BUSY; }