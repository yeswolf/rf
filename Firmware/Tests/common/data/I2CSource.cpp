//
// Created by jetbrains on 04.03.2020.
//

#include "I2CSource.h"
#include <iostream>
#include <iomanip>

using namespace std;

I2CSource::I2CSource(I2C_HandleTypeDef *hi2c, uint16_t address, bool dma) : IByteSource(dma), hi2c(hi2c),
                                                                            address(address)
{
  setDma(dma);
}

HAL_StatusTypeDef I2CSource::Send(uint8_t *data, uint16_t size, uint8_t addr , uint32_t timeout)
{
  std::cout << "sending";
  for (int i = 0; i < size; ++i)
  {
    std::cout << " 0x"
              << setfill('0') << setw(2) << right << hex
              << ((int) data[i]) << " (0b"
              << std::bitset<8>(data[i])
              << ")";
    registers[addr+i][0] = data[i];
  }
  std::cout << " to 0x"
            << setfill('0') << setw(2) << right << hex
            << (int) addr
            << std::endl;
  return HAL_OK;
};

HAL_StatusTypeDef I2CSource::SendDma(uint8_t *data, uint16_t size, uint8_t addr)
{
  return Send( data, size, addr);
}

HAL_StatusTypeDef I2CSource::Receive(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  std::cout << "receiving";
  for (int i = 0; i < size; ++i)
  {
    data[i] = registers[addr+i][0];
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

HAL_StatusTypeDef I2CSource::ReceiveDma(uint8_t *data, uint16_t size, uint8_t addr)
{
  return Receive(data, size, addr);
}

HAL_StatusTypeDef I2CSource::SendReceive(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr, uint32_t timeout)
{
  Send(txdata, size, addr);
  return Receive(rxdata, size, addr);
}

HAL_StatusTypeDef I2CSource::SendReceiveDma(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr)
{
  return SendReceive(txdata, txdata, size, addr);
}

