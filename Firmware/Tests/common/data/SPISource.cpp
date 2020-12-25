//
// Created by jetbrains on 2019-06-13.
//

#include "SPISource.h"
#include <iostream>
#include <iomanip>
#include <bitset>

using namespace std;

SPISource::SPISource(SPI_HandleTypeDef *hspi, bool dma): IByteSource(dma), hspi(hspi)
{
}

HAL_StatusTypeDef SPISource::Send(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  for (int i = 0; i < size; ++i)
  {
    registers[addr][i] = data[i];
  }
  return HAL_OK;
}

HAL_StatusTypeDef SPISource::SendDma(uint8_t *data, uint16_t size, uint8_t addr)
{
  return Send (data, size, addr);
}

HAL_StatusTypeDef SPISource::Receive(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  for (int i = 0; i < size; ++i)
  {
    data[i] = registers[addr][i];
  }
  return HAL_OK;
}

HAL_StatusTypeDef SPISource::ReceiveDma(uint8_t *data, uint16_t size, uint8_t addr)
{
  return Receive(data, size, addr);
}

HAL_StatusTypeDef SPISource::SendReceive(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr, uint32_t timeout)
{
  Send(txdata, size, addr);
  return Receive(rxdata, size, addr);
}

HAL_StatusTypeDef SPISource::SendReceiveDma(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr)
{
  return SendReceive(txdata, txdata, size, addr);
}

HAL_StatusTypeDef SPISource::Write(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout )
{
  IByteSource::Write(&addr, 1);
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
  return IByteSource::Write(data, size);
}

HAL_StatusTypeDef SPISource::Read(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  IByteSource::Write(&addr, 1);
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
  return IByteSource::WriteRead(dummy, data, size);
}

HAL_StatusTypeDef SPISource::WriteRead(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr, uint32_t timeout)
{
  Write (txdata, size, addr);
  return Read(rxdata, size, addr);
}

HAL_StatusTypeDef SPISource::Strobe(uint8_t *data, uint16_t size, uint32_t timeout)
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
