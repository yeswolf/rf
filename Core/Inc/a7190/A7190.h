#ifndef _A7190_H_
#define _A7190_H_



#ifdef __cplusplus
extern "C" {
#endif

#include <drivers/ISignal.h>
#include <drivers/SPIDriver.h>
#include "stm32f1xx_hal.h"
#include "A7190reg.h"
typedef enum
{
    BUSY_TX = 0x01,
    IDLE_TXRX = 0x02,
    BUSY_RX = 0x03,
    WAIT_TX = 0x04,
    LOCK_A7190 = 0x05
} rtx_state_t;

class A7190: public Signal
{
public:
    GPIO_TypeDef *ssPort;
    uint16_t ssPin;
    uint32_t packets;
    GPIO_TypeDef *signalPort;
    uint16_t signalPin;
    rtx_state_t rtx_state;
    SPIDriver* spi;
    SPIDriver *getSpi();
    void setSpi(SPIDriver *spi);

    A7190();

    void InitPeripherals(SPI_HandleTypeDef *hspi, GPIO_TypeDef *ssPort, uint16_t ssPin, GPIO_TypeDef *sigPort,
                         uint16_t sigPin);
    void InitPeripherals(SPI_HandleTypeDef *hspi, GPIO_TypeDef *ssPort, uint16_t ssPin);


    bool SelfCheck();

    void CS_ENABLE();

    void CS_DISABLE();

    rtx_state_t ReadState(void);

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

    void SetState(rtx_state_t state);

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
