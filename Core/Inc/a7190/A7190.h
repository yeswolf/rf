#ifndef H
#define H


#include "stm32f1xx_hal.h"
#include "A7190reg.h"
#include "define.h"
#include "main.h"
#include "SPIDriver.h"

typedef enum {
    BUSY_TX = 0x01,
    IDLE_TXRX = 0x02,
    BUSY_RX = 0x03,
    WAIT_TX = 0x04,
    LOCK_A7190 = 0x05
} rtx_state_t;

class A7190 {
public:
    SPI_HandleTypeDef *hspi;
    SPIDriver spiDriver;
    GPIO_TypeDef *ssPort;
    uint16_t ssPin;
uint32_t packets;
    GPIO_TypeDef *signalPort;
    uint16_t signalPin;

    rtx_state_t rtx_state;

    A7190();

    void InitPeripherals(SPI_HandleTypeDef *hspi, GPIO_TypeDef *ssPort, uint16_t ssPin, GPIO_TypeDef *sigPort,
                         uint16_t sigPin);


    void dmaCallback();

    bool SelfCheck();

    void CS_ENABLE();

    void CS_DISABLE();

    rtx_state_t ReadState(void);

    void WriteRegPage(Uint8, Uint8, Uint8);

    void WriteReg(Uint8, Uint8);

    Uint8 ReadReg(Uint8);

    void StrobeCmd(Uint8 src);

    Uint8 ByteSend(Uint8 src);

    void Reset(void);

    void WriteID(void);

    void ReadID(Uint8 *ID);

    Uint8 ReadRSSI(void);

    void Init(void);

    void KeyData(void);

    void FCB(void);

    void Config(void);

    void Cal(void);

    void WriteFIFO(Uint8 *txbuf, Uint16 length);

    void WriteTestFIFO();

    void ReadFIFO(Uint8 *buf, Uint16 length);

    void SetFifoLen(Uint8 length_low, Uint8 length_high);

    void SetState(rtx_state_t state);

    void SetFrequency(Uint8 channel);

    Uint32 ReadTestFIFO();

    void WaitUntilReady();

    void ErrState(void);

    void CHGroupCal(uint8_t ch);

    void SetCH(uint8_t ch);

    bool isReady() const;
};

#endif
