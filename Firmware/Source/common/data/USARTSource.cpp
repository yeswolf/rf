//
// Created by jetbrains on 11/18/20.
//

#include "USARTSource.h"

USARTSource::USARTSource(UART_HandleTypeDef *uart, bool dma) : IStringSource(dma), uart(uart)
{}

HAL_StatusTypeDef USARTSource::Send(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  return HAL_UART_Transmit(uart, data, size, timeout);
}

HAL_StatusTypeDef USARTSource::SendDma(uint8_t *data, uint16_t size, uint8_t addr)
{
  return HAL_UART_Transmit_DMA(uart, data, size);
}

HAL_StatusTypeDef USARTSource::Receive(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout)
{
  return HAL_UART_Receive(uart, data, size, timeout);
}

HAL_StatusTypeDef USARTSource::ReceiveDma(uint8_t *data, uint16_t size, uint8_t addr)
{
  return HAL_UART_Receive_DMA(uart, data, size);
}

HAL_StatusTypeDef
USARTSource::SendReceive(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr, uint32_t timeout)
{
  Send(txdata, size, addr, timeout);
  return Receive(rxdata, size, addr, timeout);
}

HAL_StatusTypeDef USARTSource::SendReceiveDma(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr)
{
  SendDma(txdata, size, addr);
  return ReceiveDma(rxdata, size, addr);
}

void USARTSource::Write(std::string message)
{
  message = message + "\r\n";
  IByteSource::Write((uint8_t *) message.c_str(), message.length());
}
