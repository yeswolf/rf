//
// Created by jetbrains on 12/18/20.
//

#ifndef RF_RTTSOURCE_H
#define RF_RTTSOURCE_H

#include <common/data/IStringSource.h>

class RTTSource: public IStringSource {
public:
  RTTSource();

public:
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

#endif //RF_RTTSOURCE_H
