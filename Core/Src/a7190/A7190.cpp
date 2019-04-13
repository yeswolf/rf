/*********************************************************************
**  Device: A7130                                                   **
**  File:   main.c                                                  **
**                                                                  **
**  Description:                                                    **
**  This file is a sample code for your reference.                  **
**  Data Rate:4MHz                                                  ** 
**                                                                  **
**  Copyright (C) 2011 AMICCOM Corp.                                **
**                                                                  **
*********************************************************************/
#include <spi.h>
#include <a7190/A7190.h>

static rtx_state_t rtx_state;
Uint8 RfBuf[64];
Uint8 TmpUint8;
Uint32 j2 = 0;
Uint8 tmp;

const Uint8 BitCount_Tab[16] = {0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4};
const Uint8 KeyData_Tab[16] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                               0x00}; //keyData code
const Uint8 FCB_Tab[20] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                           0x00, 0x00, 0x00, 0x00, 0x00}; //FCB code
const Uint8 PageTab[11] = {0x00, 0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80, 0x90, 0xA0};//page select

//-----------------------------------------------------------------------------
// 64 bytes PN9 pseudo random code
//-----------------------------------------------------------------------------
Uint8 PN9_Tab[] =
        {0xFF, 0x83, 0xDF, 0x17, 0x32, 0x09, 0x4E, 0xD1,
         0xE7, 0xCD, 0x8A, 0x91, 0xC6, 0xD5, 0xC4, 0xC4,
         0x40, 0x21, 0x18, 0x4E, 0x55, 0x86, 0xF4, 0xDC,
         0x8A, 0x15, 0xA7, 0xEC, 0x92, 0xDF, 0x93, 0x53,
         0x30, 0x18, 0xCA, 0x34, 0xBF, 0xA2, 0xC7, 0x59,
         0x67, 0x8F, 0xBA, 0x0D, 0x6D, 0xD8, 0x2D, 0x7D,
         0x54, 0x0A, 0x57, 0x97, 0x70, 0x39, 0xD2, 0x7A,
         0xEA, 0x24, 0x33, 0x85, 0xED, 0x9A, 0x1D, 0xE0
        };
//-----------------------------------------------------------------------------
// RF ID code
const Uint8 ID_Tab[8] = {0x34, 0x75, 0xC5, 0x2A, 0xC7, 0x33, 0x45, 0xF0}; //ID code
// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
//                                   NOTE                                    !!
// !!         THIS CONFIG TABLE ONLY USE ON RF CRYSTAL = 16MHz               !!
// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
const Uint8 A7190Config[] =
        {
                //      address   name              Descript
                //      -------   ----              ---------
                0x00,   //0x00  ; MODE_REG
                0x62,   //0x01  ; MODECTRL_REG	FIFO mode, Enable ARSSI, Enable AIF
                0x00,   //0x02  ; CALIBRATION_REG
                0x3F,   //0x03  ; FIFO1_REG 	FIFO end = 63+1
                0x00,   //0x04  ; FIFO2_REG
                0x00,   //0x05  ; FIFO_REG
                0x00,   //0x06  ; IDCODE_REG
                0x00,   //0x07  ; RCOSC1_REG
                0x00,   //0x08  ; RCOSC2_REG
                0x14,   //0x09  ; RCOSC3_REG
                0x00,   //0x0A  ; CKO_REG
                0x19,   //0x0B  ; GIO1 register,    SDO
                0x01,   //0x0C  ; GIO2 register,    WTR       GPIO1_REG ; GPIO2_REG
                0x1F,   //0x0D  ; DATARATE_REG
                0x5A,   //0x0E  ; PLL1_REG
                0x0E,   //0x0F  ; PLL2_REG
                0x96,   //0x10  ; PLL3_REG
                0x00,   //0x11  ; PLL4_REG
                0x04,   //0x12  ; PLL5_REG
                0x3C,   //0x13  ; CHGROUP1_REG
                0x78,   //0x14  ; CHGROUP2_REG
                0x2F,   //0x15  ; TX1_REG
                0x40,   //0x16  ; TX2_REG
                0x18,   //0x17  ; DELAY1_REG
                0x40,   //0x18  ; DELAY2_REG
                0x70,   //0x19  ; RX_REG
                0xFC,   //0x1A  ; RXGAIN1_REG
                0xC0,   //0x1B  ; RXGAIN2_REG
                0xFC,   //0x1C  ; RXGAIN3_REG
                0xCA,   //0x1D  ; RXGAIN4_REG
                0x00,   //0x1E  ; RSSI_REG
                0xF1,   //0x1F  ; ADC_REG
                0x0C,   //0x20  ; CODE1_REG
                0x0F,   //0x21  ; CODE2_REG
                0x2A,   //0x22  ; CODE3_REG
                0xE5,   //0x23  ; IFCAL1_REG
                0x01,   //0x24  ; IFCAL2_REG
                0x8F,   //0x25  ; VCOCCAL_REG
                0xD0,   //0x26  ; VCOCAL1_REG
                0x80,   //0x27  ; VCOCAL2_REG
                0x70,   //0x28  ; VCODEVCAL1_REG
                0x36,   //0x29  ; VCODEVCAL2_REG
                0x00,   //0x2A  ; DASP_REG
                0xFF,   //0x2B  ; VCOMODDELAY_REG
                0x50,   //0x2C  ; BATTERY_REG
                0xD0,   //0x2D  ; TXTEST_REG
                0x57,   //0x2E  ; RXDEM1_REG
                0x74,   //0x2F  ; RXDEM2_REG
                0xF3,   //0x30  ; CPC1_REG
                0x33,   //0x31  ; CPC2_REG
                0xCD,   //0x32  ; CRYSTALTEST_REG
                0x15,   //0x33  ; PLLTEST_REG
                0x09,   //0x34  ; VCOTEST_REG
                0x00,   //0x35  ; RFANALOG_REG
                0x00,   //0x36  ; KEYDATA_REG
                0x77,   //0x37  ; CHSELECT_REG
                0x00,   //0x38  ; ROMP_REG
                0x00,   //0x39  ; DATARATECLOCK
                0x00,   //0x3A  ; FCR_REG
                0x00,   //0x3B  ; ARD_REG
                0x00,   //0x3C  ; AFEP_REG
                0x00,   //0x3D  ; FCB_REG
                0x00,   //0x3E  ; KEYC_REG
                0x00    //0x3F  ; USID_REG
        };
const Uint8 Addr2A_Config[] =
        {
                0xF7, //page0,
                0x51, //page1,
                0xF0, //Page2,
                0x80, //page3,
                0x80, //page4,
                0x08, //page5,
                0x00, //page6,
                0x00, //page7,
                0x00, //page8,
                0x3C, //page9,
                0x00, //pageA,
        };
const Uint8 Addr38_Config[] =
        {
                0x00, //page0,
                0x00, //page1,
                0x30, //page2,
                0xA4, //page3,
                0x20, //page4,
        };
/*********************************************************************
**  function Declaration
*********************************************************************/
/*********************************************************************
** Err_State
*********************************************************************/
void A7190::ErrState(void) {
    //ERR display
    //Error Proc...
    printf("a7190: error state...");
    while (1) { ;
    }
}

/*********************************************************************
** WriteReg_Page
*********************************************************************/
void A7190::WriteRegPage(Uint8 addr, Uint8 wbyte, Uint8 page) {
    WriteReg(RFANALOG_REG, A7190Config[RFANALOG_REG] | PageTab[page]);//page select
    WriteReg(addr, wbyte);
}

/************************************************************************
**  WriteReg
************************************************************************/
void A7190::WriteReg(uint8_t addr, Uint8 dataByte) {
    CS_ENABLE();
    __NOP();
    __NOP();
    addr |= 0x00; //bit cmd=0,r/w=0
    ByteSend(addr);
    //send data byte
    ByteSend(dataByte);
    CS_DISABLE();
}
/************************************************************************
**  ReadReg
************************************************************************/
Uint8 A7190::ReadReg(Uint8 addr) {
    CS_ENABLE();
    __NOP();
    __NOP();

    addr |= 0x40; //bit cmd=0,r/w=1
    ByteSend(addr);
    //read data
    tmp = ByteSend(0xff);//0xff is dummy data
    CS_DISABLE();
    return tmp;
}

/*********************************************************************
** Strobe Command
*********************************************************************/
void A7190::StrobeCmd(Uint8 src) {
    CS_ENABLE();
    __NOP();
    __NOP();
    ByteSend(src);
    CS_DISABLE();
}
/************************************************************************
**  ByteSend
************************************************************************/
Uint8 A7190::ByteSend(Uint8 src) {
    uint8_t res = 0;
    HAL_StatusTypeDef result = HAL_SPI_TransmitReceive(hspi, &src, &res, 1, HAL_MAX_DELAY);
    return res;
}

/************************************************************************
**  WriteID
************************************************************************/
void A7190::WriteID(void) {
    Uint8 i;
    Uint8 addr;

    addr = IDCODE_REG; //send address 0x06, bit cmd=0, r/w=0
    CS_ENABLE();
    __NOP();
    __NOP();
    ByteSend(addr);
    for (i = 0; i < 8; i++)
        ByteSend(ID_Tab[i]);
    CS_DISABLE();
}

void A7190::ReadID(Uint8 *ID) {
    Uint8 i;
    Uint8 addr;

    addr = IDCODE_REG | 0x40;
    CS_ENABLE();
    __NOP();
    __NOP();
    ByteSend(addr);
    for (i = 0; i < 8; i++)
        *(ID++) = ByteSend(0xff);
    CS_DISABLE();
}

Uint8 A7190::ReadRSSI(void) {
    Uint8 i;
    Uint8 addr;

    addr = RSSI_REG | 0x40;
    CS_ENABLE();
    __NOP();
    __NOP();
    ByteSend(addr);
    for (i = 0; i < 1; i++)
        i = ByteSend(0xff);
    CS_DISABLE();
    return i;
}

/************************************************************************
**  Reset_RF
************************************************************************/
void A7190::Reset(void) {
    WriteReg(MODE_REG, 0x00); //reset RF chip
}

/*********************************************************************
** CHGroupCal
*********************************************************************/
void A7190::CHGroupCal(Uint8 ch) {

    Uint8 tmp;
    Uint8 vb, vbcf;
    Uint8 deva, adev;

    WriteReg(PLL1_REG, ch);

    WriteReg(CALIBRATION_REG, 0x0C);
    do {
        tmp = ReadReg(CALIBRATION_REG);
        tmp &= 0x0C;
    } while (tmp);

    //for check
    tmp = ReadReg(VCOCAL1_REG);
    vb = tmp & 0x07;
    vbcf = (tmp >> 3) & 0x01;

    tmp = ReadReg(VCODEVCAL1_REG);
    deva = tmp;

    tmp = ReadReg(VCODEVCAL2_REG);
    adev = tmp;

    if (vbcf)
        ErrState();
}

/*********************************************************************
** calibration
*********************************************************************/
void A7190::Cal(void) {
    uint8_t tmp;
    Uint8 fb, rh, rl, fcd, vcb, vccf, rhc, rlc;

    //==================================================
    // calibration FBC, RCC, RSSC
    StrobeCmd(CMD_PLL);
    WriteReg(RX_REG, 0x30);
    WriteReg(CALIBRATION_REG, 0x23);
    do {
        tmp = ReadReg(CALIBRATION_REG);
    } while (tmp & 0x23);

    //calibration VBC,VDC procedure
    CHGroupCal(30); //calibrate channel group Bank I
    CHGroupCal(90); //calibrate channel group Bank II
    CHGroupCal(150); //calibrate channel group Bank III
    StrobeCmd(CMD_STBY); //return to STBY state

    tmp = ReadReg(IFCAL1_REG);

    fb = tmp & 0x0F;
    Uint8 fbcf = (tmp >> 4) & 0x01;
    rh = ReadReg(RXGAIN2_REG);
    rl = ReadReg(RXGAIN3_REG);

    tmp = ReadReg(IFCAL2_REG);
    fcd = tmp & 0x1F;

    rhc = ReadReg(RXGAIN2_REG);
    rlc = ReadReg(RXGAIN3_REG);

    WriteReg(RX_REG, 0x70);
}

/*********************************************************************
** Config
*********************************************************************/
void A7190::Config(void) {
    Uint8 i;

    //0x00 mode register, for reset
    //0x05 fifo data register
    //0x06 id code register
    //0x3F USID register, read only
    //0x36 key data, 16 bytes
    //0x3D FCB register,4 bytes

    for (i = 0x01; i <= 0x02; i++)
        WriteReg(i, A7190Config[i]);

    WriteReg(0x04, A7190Config[0x04]);

    for (i = 0x07; i <= 0x29; i++)
        WriteReg(i, A7190Config[i]);

    for (i = 0; i <= 10; i++)//0x2A DAS
        WriteRegPage(0x2A, Addr2A_Config[i], i);

    for (i = 0x2B; i <= 0x34; i++)
        WriteReg(i, A7190Config[i]);

    WriteReg(0x35, 0x00);
    WriteReg(0x37, A7190Config[0x37]);

    for (i = 0; i <= 4; i++)//0x38 ROM
        WriteRegPage(0x38, Addr38_Config[i], i);

    for (i = 0x39; i <= 0x3C; i++)
        WriteReg(i, A7190Config[i]);

    WriteReg(0x3E, A7190Config[0x3E]);
    WriteReg(0x3F, A7190Config[0x3F]);
}

/*********************************************************************
** Write KeyData
*********************************************************************/
void A7190::KeyData(void) {
    Uint8 i;
    Uint8 addr;

    addr = KEYDATA_REG; //send address 0x06, bit cmd=0, r/w=0
    CS_ENABLE();
    ByteSend(addr);
    for (i = 0; i < 16; i++)
        ByteSend(KeyData_Tab[i]);
    CS_DISABLE();
}

/*********************************************************************
** Write FCB
*********************************************************************/
void A7190::FCB(void) {
    Uint8 i;
    Uint8 addr;

    addr = FCB_REG; //send address 0x06, bit cmd=0, r/w=0
    CS_ENABLE();
    ByteSend(addr);
    for (i = 0; i < 20; i++)
        ByteSend(FCB_Tab[i]);
    CS_DISABLE();
}

/*********************************************************************
** SetCH
*********************************************************************/
void A7190::SetCH(Uint8 ch) {
    WriteReg(PLL1_REG, ch); //RF freq = RFbase + (CH_Step * ch)
}

/*********************************************************************
** initRF
*********************************************************************/
void A7190::Init(void) {
    uint8_t id[8] = {0};
    HAL_Delay(100);
    Reset(); //reset A7190 RF chip
    WriteID(); //write ID code
    Config(); //config A7190 chip
    ReadID(id);
    Cal(); //calibration IF,VCO,VCOC
    //Here official code ends



//    StrobeCmd(CMD_STBY);      // wakeup RFIC
//    SetCH(100);
//
//    WriteReg(TXTEST_REG, 0xCB);     //  TX power = 20dBm
//    WriteReg(DATARATECLOCK, 0x00);      //  Data rate = 4M
//    WriteReg(MODECTRL_REG, 0x62);   //  FIFO mode
//    WriteReg(CODE1_REG, 0x0F);       //  disable CRC check function
//     FIFO len 0x01ff=512Bytes
//    SetFifoLen(0xff, 0x01);
//
//
//    StrobeCmd(CMD_SLEEP);     // let RF to sleep mode
//    StrobeCmd(CMD_STBY);      // wakeup RFIC
//    StrobeCmd(CMD_RX);
//    StrobeCmd(CMD_RFR);
//    SetState(IDLE_TXRX);
}

//**********************************************************************
//  WriteFIFO
//**********************************************************************
void A7190::WriteFIFO(Uint8 *txbuf, Uint16 length) {
    Uint16 i;
    // set FIFO length
    // Reset TX FIFO point

    CS_ENABLE();
    __NOP();
    __NOP();
    ByteSend(FIFO_REG);

    for (i = 0; i < length; i++) {
        ByteSend(*txbuf);
        txbuf++;
    }
    CS_DISABLE();
}

void A7190::SetFifoLen(Uint8 length_low, Uint8 length_high) {
    CS_ENABLE();
    __NOP();
    __NOP();
    ByteSend(FIFO1_REG);
    ByteSend(length_low);    //low byte
    ByteSend(length_high);    //high byte
    CS_DISABLE();
}

void A7190::WriteTestFIFO(uint16_t length) {
    Uint16 i;
    CS_ENABLE();
    ByteSend(FIFO_REG);
    for (i = 0; i < length; i++) {
        ByteSend(i);
    }
    CS_DISABLE();
}


void A7190::WriteFIFO1() {
    Uint16 i;
    CS_ENABLE();
    ByteSend(FIFO_REG);
    for (i = 0; i < 64; i++) {
        ByteSend(i);
    }
    CS_DISABLE();
}

void A7190::WriteFIFO2(Uint16 length) {
    Uint16 i;
    Uint8 Num[8];
    Uint8 temp[3];
    CS_ENABLE();
    // DelayUs(10);
    __NOP();
    __NOP();
    ByteSend(FIFO_REG);
    if (j2 > 5000000)
        j2 = 0;
    j2++;
    temp[0] = j2 & 0xFF;
    temp[1] = (j2 >> 8) & 0xFF;
    temp[2] = (j2 >> 16) & 0xFF;
    for (i = 0; i < 3; i++)
        ByteSend(temp[i]);
    for (i = 3; i < length; i++)
        ByteSend(i);
    CS_DISABLE();
}

void A7190::ReadFIFO(Uint8 *bf, Uint16 length) {
    Uint16 i;

    CS_ENABLE();
    ByteSend(FIFO_REG | 0x40);
    for (i = 0; i < length; i++)
        bf[i] = ByteSend(0xff);  //0xff is dummy data
    CS_DISABLE();
}

Uint8 A7190::ReadFIFO1(Uint8 length) {
    Uint8 i;

    CS_ENABLE();
    ByteSend(FIFO_REG | 0x40);
    //  for(i = 0; i <length; i++)
    i = ByteSend(0xff);  //0xff is dummy data
    CS_DISABLE();
    return i;
}

Uint32 A7190::ReadTestFIFO(Uint8 *tmpbuf, int length) {
    int i;
    Uint8 cmd;
    uint8_t Err_BitCnt = 0;
    cmd = FIFO_REG | 0x40; //address 0x05, bit cmd=0, r/w=1

    CS_ENABLE();

    ByteSend(cmd);

    HAL_StatusTypeDef result = HAL_SPI_Receive(hspi, tmpbuf, length, HAL_MAX_DELAY);

    for (i = 0; i < length; i++) {
        if ((tmpbuf[i] ^ i) != 0) {
            Err_BitCnt++;
        }
    }
    CS_DISABLE();
    return Err_BitCnt;
}

void A7190::SetFrequency(Uint8 channel) {
    WriteReg(PLL1_REG, channel);
}

rtx_state_t A7190::ReadState() {
    return rtx_state;
}

void A7190::SetState(rtx_state_t state) {
    rtx_state = state;
}

A7190::A7190(SPI_HandleTypeDef *hspi, GPIO_TypeDef *ssPort, uint16_t ssPin) : hspi(hspi), ssPort(ssPort),
                                                                              ssPin(ssPin) {}

void A7190::CS_ENABLE() {
    HAL_GPIO_WritePin(ssPort, ssPin, GPIO_PIN_RESET);
}

void A7190::CS_DISABLE() {
    HAL_GPIO_WritePin(ssPort, ssPin, GPIO_PIN_SET);
}

A7190::A7190() {

}

void A7190::InitPeripherals(SPI_HandleTypeDef *phspi, GPIO_TypeDef *pssPort, uint16_t pssPin) {
    this->hspi = phspi;
    this->ssPort = pssPort;
    this->ssPin = pssPin;
}

bool A7190::FIFOReady() {
    return HAL_GPIO_ReadPin(ssPort, ssPin);
}

