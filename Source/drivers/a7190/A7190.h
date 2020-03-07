#ifndef _A7190_H_
#define _A7190_H_

#include <drivers/common/ISignal.h>
#include <drivers/SPIDriver.h>
#include <drivers/Gpio.h>
#include "stm32f1xx_hal.h"
#include "A7190reg.h"

#ifdef __cplusplus
extern "C" {
#endif

class A7190 : public ISignal {
private:
  Gpio *cs;
  uint32_t packets;
  SPIDriver *spi;
public:
  SPIDriver *getSpi() const;

  A7190();

  void InitPeripherals(SPI_HandleTypeDef *hspi, GPIO_TypeDef *ssPort, uint16_t ssPin);


  bool SelfCheck();

  void WriteRegPage(uint8_t, uint8_t, uint8_t);

  void WriteReg(uint8_t, uint8_t);

  uint8_t ReadReg(uint8_t);

  void StrobeCmd(uint8_t src);

  uint8_t ByteSend(uint8_t src);

  void Reset(void);

  void WriteID(void);

  void ReadID(uint8_t *ID);

  uint8_t ReadRSSI(void);

  void Init(void);

  void KeyData(void);

  void FCB(void);

  void Config(void);

  void Cal(void);

  void WriteFIFO(uint8_t *txbuf, uint16_t length);

  void WriteTestFIFO(uint8_t *buffer);

  void ReadFIFO(uint8_t *buf, uint16_t length);

  void SetFifoLen(uint8_t length_low, uint8_t length_high);

  void SetFifoLen(uint16_t length);

  void SetFrequency(uint8_t channel);

  uint32_t ReadTestFIFO(uint8_t *bf);

  void ErrState(void);

  void CHGroupCal(uint8_t ch);

  void SetCH(uint8_t ch);

};
#ifdef __cplusplus
}
#endif
#endif
