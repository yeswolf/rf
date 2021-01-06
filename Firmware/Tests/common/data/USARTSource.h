//
// Created by jetbrains on 11/18/20.
//

#ifndef RF_USARTSOURCE_H
#define RF_USARTSOURCE_H
#include "stm32f1xx_hal.h"
#include "IByteSource.h"
#include <common/data/IStringSource.h>

class USARTSource: public IStringSource {
private:
  UART_HandleTypeDef* uart;
public:
  USARTSource(UART_HandleTypeDef *uart, bool dma);

  void Write(std::string message) override;

protected:
  HAL_StatusTypeDef Send(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout) override;

  HAL_StatusTypeDef SendDma(uint8_t *data, uint16_t size, uint8_t addr) override;

  HAL_StatusTypeDef Receive(uint8_t *data, uint16_t size, uint8_t addr, uint32_t timeout) override;

  HAL_StatusTypeDef ReceiveDma(uint8_t *data, uint16_t size, uint8_t addr) override;

  HAL_StatusTypeDef
  SendReceive(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr, uint32_t timeout) override;

  HAL_StatusTypeDef SendReceiveDma(uint8_t *txdata, uint8_t *rxdata, uint16_t size, uint8_t addr) override;
};

#endif //RF_USARTSOURCE_H
