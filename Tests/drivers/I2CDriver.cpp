//
// Created by jetbrains on 04.03.2020.
//

#include "I2CDriver.h"
#include <iostream>
#include <iomanip>

using namespace std;

I2CDriver::I2CDriver(I2C_HandleTypeDef *hi2c, uint16_t address, bool dma)
{
  setDma(false);
}

HAL_StatusTypeDef I2CDriver::Send(uint8_t addr, uint8_t *data, uint16_t size)
{
  std::cout << "sending 0x"
            << setfill('0') << setw(2) << right << hex
            << ((int) data[0]) << " (0b"
            << std::bitset<8>(data[0])
            << ") to 0x"
            << setfill('0') << setw(2) << right << hex
            << (int)addr
            << std::endl;
  registers[addr] = data[0];
  return HAL_OK;
};

HAL_StatusTypeDef I2CDriver::SendDma(uint8_t addr, uint8_t *data, uint16_t size)
{
  return Send(addr, data, size);
}

HAL_StatusTypeDef I2CDriver::Receive(uint8_t addr, uint8_t *data, uint16_t size)
{
  data[0] = registers[addr];
  std::cout << "receiving 0x"
            << setfill('0') << setw(2) << right << hex
            << ((int) data[0]) << " (0b"
            << std::bitset<8>(data[0])
            << ") from 0x"
            << setfill('0') << setw(2) << right << hex
            << (int)addr
            << std::endl;
  return HAL_OK;
}

HAL_StatusTypeDef I2CDriver::ReceiveDma(uint8_t addr, uint8_t *data, uint16_t size)
{
  return Receive(addr, data, size);
}

HAL_StatusTypeDef I2CDriver::SendReceive(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  Send(addr, txdata, size);
  return Receive(addr, rxdata, size);
}

HAL_StatusTypeDef I2CDriver::SendReceiveDma(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  return SendReceive(addr, txdata, txdata, size);
}
