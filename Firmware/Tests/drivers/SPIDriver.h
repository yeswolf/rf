//
// Created by jetbrains on 07.03.2020.
//

#ifndef RF_SPIDRIVER_H
#define RF_SPIDRIVER_H

#include <common/data/IByteSource.h>

#ifdef __cplusplus
extern "C" {
#endif
class SPISource : public IByteSource {
private:
  uint8_t registers[512][512] = {0};
  SPI_HandleTypeDef *hspi;
public:
  SPISource(SPI_HandleTypeDef *hspi, bool dma);

  HAL_StatusTypeDef Write(uint8_t addr, uint8_t *data, uint16_t size) override;

  HAL_StatusTypeDef Read(uint8_t addr, uint8_t *data, uint16_t size) override;

  HAL_StatusTypeDef WriteRead(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size) override;

  HAL_StatusTypeDef Strobe(uint8_t *data, uint16_t size) override;

protected:
  HAL_StatusTypeDef Send(uint8_t addr, uint8_t *data, uint16_t size) override;

  HAL_StatusTypeDef SendDma(uint8_t addr, uint8_t *data, uint16_t size) override;

  HAL_StatusTypeDef Receive(uint8_t addr, uint8_t *data, uint16_t size) override;

  HAL_StatusTypeDef ReceiveDma(uint8_t addr, uint8_t *data, uint16_t size) override;

  HAL_StatusTypeDef SendReceive(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size) override;

  HAL_StatusTypeDef SendReceiveDma(uint8_t addr, uint8_t *txdata, uint8_t *rxdata, uint16_t size) override;


};
#ifdef __cplusplus
}
#endif

#endif //RF_SPIDRIVER_H
