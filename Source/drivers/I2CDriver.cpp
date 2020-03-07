//
// Created by jetbrains on 03.03.2020.
//

#include "I2CDriver.h"


I2CDriver::I2CDriver(I2C_HandleTypeDef *hi2c, uint16_t address, bool dma) : hi2c(hi2c),
                                                                                       address(address)
{
  setDma(dma);
}

HAL_StatusTypeDef I2CDriver::Send(uint8_t addr, uint8_t *data, uint16_t size)
{
  return HAL_I2C_Mem_Write(this->hi2c, this->address, addr, I2C_MEMADD_SIZE_8BIT, data, size, HAL_MAX_DELAY);
}

HAL_StatusTypeDef I2CDriver::SendDma(uint8_t addr, uint8_t *data, uint16_t size)
{
  return HAL_I2C_Mem_Write_DMA(this->hi2c, this->address, addr, I2C_MEMADD_SIZE_8BIT, data, size);
}

HAL_StatusTypeDef I2CDriver::Receive(uint8_t addr, uint8_t *data, uint16_t size)
{
  return HAL_I2C_Mem_Read(this->hi2c, this->address, addr, I2C_MEMADD_SIZE_8BIT, data, size, HAL_MAX_DELAY);
}

HAL_StatusTypeDef I2CDriver::ReceiveDma(uint8_t addr, uint8_t *data, uint16_t size)
{
  return HAL_I2C_Mem_Read_DMA(this->hi2c, this->address, addr, I2C_MEMADD_SIZE_8BIT, data, size);
}

HAL_StatusTypeDef I2CDriver::SendReceive(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  HAL_StatusTypeDef result = Send(addr, txdata, size);
  result = Receive(addr, rxdata, size);
  return result;
}

HAL_StatusTypeDef I2CDriver::SendReceiveDma(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  HAL_StatusTypeDef result = SendDma(addr, txdata, size);
  result = ReceiveDma(addr, rxdata, size);
  return result;
}