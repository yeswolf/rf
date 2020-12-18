//
// Created by jetbrains on 12/18/20.
//

#include <SEGGER_RTT.h>
#include "RTTSource.h"

void RTTSource::Write(std::string message)
{
  message = message + "\r\n";
  IByteSource::Write((uint8_t *) message.c_str(), message.length());
}

RTTSource::RTTSource() : IStringSource(false)
{}

HAL_StatusTypeDef RTTSource::Send(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  SEGGER_RTT_Write(0, data, size);
  return HAL_OK;
}

HAL_StatusTypeDef RTTSource::SendDma(uint8_t *data, uint16_t size, uint8_t addr)
{
  return HAL_BUSY;
}

HAL_StatusTypeDef RTTSource::Receive(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  return HAL_BUSY;
}

HAL_StatusTypeDef RTTSource::ReceiveDma(uint8_t *data, uint16_t size, uint8_t addr)
{
  return HAL_BUSY;
}

HAL_StatusTypeDef
RTTSource::SendReceive(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr, uint32_t timeout)
{
  return HAL_BUSY;
}

HAL_StatusTypeDef RTTSource::SendReceiveDma(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr)
{
  return HAL_BUSY;
}
