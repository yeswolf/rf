//
// Created by jetbrains on 2019-06-13.
//

#include "drivers/SPIDriver.h"
#include <iostream>
#include <iomanip>
#include <bitset>

using namespace std;

SPISource::SPISource(SPI_HandleTypeDef *hspi, bool dma)
{
  this->hspi = hspi;
  setDma(false);
}

HAL_StatusTypeDef SPISource::Send(uint8_t addr, uint8_t *data, uint16_t size)
{
  for (int i = 0; i < size; ++i)
  {
    registers[addr][i] = data[i];
  }
  return HAL_OK;
}

HAL_StatusTypeDef SPISource::SendDma(uint8_t addr, uint8_t *data, uint16_t size)
{
  return Send(addr, data, size);
}

HAL_StatusTypeDef SPISource::Receive(uint8_t addr, uint8_t *data, uint16_t size)
{
  for (int i = 0; i < size; ++i)
  {
    data[i] = registers[addr][i];
  }
  return HAL_OK;
}

HAL_StatusTypeDef SPISource::ReceiveDma(uint8_t addr, uint8_t *data, uint16_t size)
{
  return Receive(addr, data, size);
}

HAL_StatusTypeDef SPISource::SendReceive(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  Send(addr, txdata, size);
  return Receive(addr, rxdata, size);
}

HAL_StatusTypeDef SPISource::SendReceiveDma(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  return SendReceive(addr, txdata, txdata, size);
}

HAL_StatusTypeDef SPISource::Write(uint8_t addr, uint8_t *data, uint16_t size)
{
  IByteSource::Write(0, &addr, 1);
  std::cout << "sending";
  for (int i = 0; i < size; ++i)
  {
    std::cout << " 0x"
              << setfill('0') << setw(2) << right << hex
              << (int) data[i] << " (0b"
              << std::bitset<8>(data[i])
              << ") ";
  }
  std::cout
      << "to 0x"
      << setfill('0') << setw(2) << right << hex
      << (int) addr
      << std::endl;
  return IByteSource::Write(0, data, size);
}

HAL_StatusTypeDef SPISource::Read(uint8_t addr, uint8_t *data, uint16_t size)
{
  IByteSource::Write(0, &addr, 1);
  std::cout << "receiving";
  for (int i = 0; i < size; ++i)
  {
    std::cout << " 0x"
              << setfill('0') << setw(2) << right << hex
              << (int) data[i] << " (0b"
              << std::bitset<8>(data[i])
              << ")";
  }
  std::cout << " from 0x"
            << setfill('0') << setw(2) << right << hex
            << (int) addr
            << std::endl;
  uint8_t *dummy = new uint8_t[size];
  return IByteSource::WriteRead(0, dummy, data, size);
}

HAL_StatusTypeDef SPISource::WriteRead(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  Write(addr, txdata, size);
  return Read(addr, rxdata, size);
}

HAL_StatusTypeDef SPISource::Strobe(uint8_t *data, uint16_t size)
{
  std::cout << "send strobe";
  int threshold = 30;
  for (int i = 0; i < size && i < threshold; ++i)
  {
    std::cout << " 0x"
              << setfill('0') << setw(2) << right << hex
              << ((int) data[i]) << " (0b"
              << std::bitset<8>(data[i])
              << ")";
    if (i == threshold - 1)
    {
      std::cout << " (...)";
    }

  }
  std::cout << std::endl;
  return IByteSource::Strobe(data, size);
}
