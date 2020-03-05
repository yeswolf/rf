//
// Created by jetbrains on 03.03.2020.
//

#include "I2CDriver.h"

I2CDriver::I2CDriver(I2C_HandleTypeDef *hi2c, uint16_t address, bool dma):hi2c(hi2c), address(address)
{
  this->dma = dma;
}

HAL_StatusTypeDef I2CDriver::Send(uint16_t addr, uint8_t *data, uint16_t size)
{
  Start();
  HAL_StatusTypeDef result;
  if (this->dma)
  {
    result = HAL_I2C_Mem_Write_DMA(this->hi2c, this->address, addr, I2C_MEMADD_SIZE_8BIT, data, size);
    Wait();
  } else
  {
    result = HAL_I2C_Mem_Write(this->hi2c, this->address, addr, I2C_MEMADD_SIZE_8BIT, data, size, HAL_MAX_DELAY);
    Finish();
  }
  return result;
}

HAL_StatusTypeDef I2CDriver::Receive(uint16_t addr, uint8_t *data, uint16_t size)
{
  Start();
  HAL_StatusTypeDef result;
  if (this->dma)
  {
    result = HAL_I2C_Mem_Read_DMA(this->hi2c, this->address, addr, I2C_MEMADD_SIZE_8BIT, data, size);
    Wait();
  } else
  {
    result = HAL_I2C_Mem_Read(this->hi2c, this->address, addr, I2C_MEMADD_SIZE_8BIT, data, size, HAL_MAX_DELAY);
    Finish();
  }
  return result;
}