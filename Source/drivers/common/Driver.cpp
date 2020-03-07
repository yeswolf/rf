//
// Created by jetbrains on 07.03.2020.
//

#include "Driver.h"


HAL_StatusTypeDef Driver::Write(uint8_t addr, uint8_t *data, uint16_t size)
{
  Start();
  HAL_StatusTypeDef result;
  if (isDma()) {
    result = SendDma(addr, data, size);
    Wait();
  } else {
    result = Send(addr, data, size);
    Finish();
  }
  return result;

}

HAL_StatusTypeDef Driver::Read(uint8_t addr, uint8_t *data, uint16_t size)
{
  Start();
  HAL_StatusTypeDef result;
  if (isDma()) {
    result = ReceiveDma(addr, data, size);
    Wait();
  } else {
    result = Receive(addr, data, size);
    Finish();
  }
  return result;
}

HAL_StatusTypeDef Driver::WriteRead(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  Start();
  HAL_StatusTypeDef result;
  if (isDma()) {
    result = SendReceiveDma(addr, txdata, rxdata, size);
    Wait();
  } else {
    result = SendReceive(addr, txdata, rxdata, size);
    Finish();
  }
  return result;
}

HAL_StatusTypeDef Driver::Strobe(uint8_t *data, uint16_t size)
{
  return Send(0, data, size);
}

HAL_StatusTypeDef Driver::Send(uint8_t addr, uint8_t *data, uint16_t size)
{
  return HAL_ERROR;
}

HAL_StatusTypeDef Driver::SendDma(uint8_t addr, uint8_t *data, uint16_t size)
{
  return HAL_ERROR;
}

HAL_StatusTypeDef Driver::Receive(uint8_t addr, uint8_t *data, uint16_t size)
{
  return HAL_ERROR;
}

HAL_StatusTypeDef Driver::ReceiveDma(uint8_t addr, uint8_t *data, uint16_t size)
{
  return HAL_ERROR;
}

HAL_StatusTypeDef Driver::SendReceive(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  return HAL_ERROR;
}

HAL_StatusTypeDef Driver::SendReceiveDma(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size)
{
  return HAL_ERROR;
}
