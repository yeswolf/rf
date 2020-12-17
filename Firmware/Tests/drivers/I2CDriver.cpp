//
// Created by jetbrains on 04.03.2020.
//

#include "I2CDriver.h"
#include <iostream>
#include <iomanip>
#include <bitset>
#include <drivers/I2CDriver.h>

using namespace std;

I2CSource::I2CSource(I2C_HandleTypeDef *hi2c, uint16_t address, bool dma)
{
  setDma(dma);
}

HAL_StatusTypeDef I2CSource::Send(uint8_t addr, uint8_t *data, uint16_t size)
{
  std::cout << "sending";
  for (int i = 0; i < size; ++i)
  {
    std::cout << " 0x"
              << setfill('0') << setw(2) << right << hex
              << ((int) data[i]) << " (0b"
              << std::bitset<8>(data[i])
              << ")";
    registers[addr][i] = data[i];
  }
  std::cout << " to 0x"
            << setfill('0') << setw(2) << right << hex
            << (int) addr
            << std::endl;
  return HAL_OK;
};

HAL_StatusTypeDef I2CSource::SendDma(uint8_t addr, uint8_t *data, uint16_t size)
{
  return Send(addr, data, size);
}

HAL_StatusTypeDef I2CSource::Receive(uint8_t addr, uint8_t *data, uint16_t size)
{
  std::cout << "receiving";
  for (int i = 0; i < size; ++i)
  {
    data[i] = registers[addr][i];
    std::cout << " 0x"
              << setfill('0') << setw(2) << right << hex
              << ((int) data[i]) << " (0b"
              << std::bitset<8>(data[i])
              << ")";
  }
  std::cout << " from 0x"
            << setfill('0') << setw(2) << right << hex
            << (int) addr
            << std::endl;
  return HAL_OK;
}

HAL_StatusTypeDef I2CSource::ReceiveDma(uint8_t addr, uint8_t *data, uint16_t size)
{
  return Receive(addr, data, size);
}

HAL_StatusTypeDef I2CSource::SendReceive(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  Send(addr, txdata, size);
  return Receive(addr, rxdata, size);
}

HAL_StatusTypeDef I2CSource::SendReceiveDma(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  return SendReceive(addr, txdata, txdata, size);
}
