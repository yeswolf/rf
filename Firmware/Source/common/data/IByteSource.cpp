//
// Created by jetbrains on 07.03.2020.
//

#include "IByteSource.h"

HAL_StatusTypeDef IByteSource::Write(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  Start();
  HAL_StatusTypeDef result;
  if (isDma())
  {
    result = SendDma(data, size, addr);
    Wait();
  } else
  {
    result = Send(data, size, addr, timeout);
    Finish();
  }
  return result;

}

HAL_StatusTypeDef IByteSource::Read(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  Start();
  HAL_StatusTypeDef result;
  if (isDma())
  {
    result = ReceiveDma(data, size, addr);
    Wait();
  } else
  {
    result = Receive(data, size, addr, timeout);
    Finish();
  }
  return result;
}

HAL_StatusTypeDef
IByteSource::WriteRead(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr, uint32_t timeout)
{
  Start();
  HAL_StatusTypeDef result;
  if (isDma())
  {
    result = SendReceiveDma(txdata, rxdata, size, addr);
    Wait();
  } else
  {
    result = SendReceive(txdata, rxdata, size, addr, timeout);
    Finish();
  }
  return result;
}

HAL_StatusTypeDef IByteSource::Strobe(uint8_t *data, uint16_t size, uint32_t timeout)
{
  Start();
  HAL_StatusTypeDef result;
  if (isDma())
  {
    result = SendDma(data, size);
    Wait();
  } else
  {
    result = Send(data, size);
    Finish();
  }
  return result;
}

IByteSource::IByteSource(bool dma) : IDMASource(dma)
{}
