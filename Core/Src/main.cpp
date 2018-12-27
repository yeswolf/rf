/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  ** This notice applies to any and all portions of this file
  * that are not between comment pairs USER CODE BEGIN and
  * USER CODE END. Other portions of this file, whether 
  * inserted by the user or by software development tools
  * are owned by their respective copyright owners.
  *
  * COPYRIGHT(c) 2018 STMicroelectronics
  *
  * Redistribution and use in source and binary forms, with or without modification,
  * are permitted provided that the following conditions are met:
  *   1. Redistributions of source code must retain the above copyright notice,
  *      this list of conditions and the following disclaimer.
  *   2. Redistributions in binary form must reproduce the above copyright notice,
  *      this list of conditions and the following disclaimer in the documentation
  *      and/or other materials provided with the distribution.
  *   3. Neither the name of STMicroelectronics nor the names of its contributors
  *      may be used to endorse or promote products derived from this software
  *      without specific prior written permission.
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "i2c.h"
#include "i2s.h"
#include "spi.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32f1xx_it.h"
#include <menu/screens/base/NavigationController.h>
#include <adafruit/Adafruit_SSD1306.h>
#include <menu/screens/BootScreen.h>
#include <menu/screens/MainMenuScreen.h>
#include <menu/sources/EncoderInputSource.h>
#include <menu/sources/KeyboardInputSource.h>
#include <tim.h>
#include <nrf24/nrf24.h>
#include <stdbool.h>


//NavigationController navigationController;
//
//Adafruit_SSD1306 display(&hi2c1, SSD1306_I2C_ADDRESS);
//
//BootScreen bootScreen(&display);
//
//MainMenuScreen menuScreen(&display);
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
/* Private variables ---------------------------------------------------------*/



/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_NVIC_Init(void);
/* USER CODE BEGIN PFP */
/* Private function prototypes -----------------------------------------------*/

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
//    navigationController.itr(KEYBOARD);
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim) {
//    navigationController.itr(ENCODER);
}

#define BUFFER_LENGTH 2000
#define TEST_BUFFER_LENGTH 16

uint16_t bufferIn[BUFFER_LENGTH];
uint16_t bufferOut[BUFFER_LENGTH];
uint16_t bufferTest[TEST_BUFFER_LENGTH] = {8000, 100, 8000, 5000, 5000, 8000, 100, 8000, 8000, 100, 8000, 5000, 5000, 8000, 100, 8000};

bool started = false;

//
// Created by ilia.motornyi on 13-Dec-18.
//
// Buffer to store a payload of maximum width
static uint16_t nRF24_payload[8];

// Pipe number
nRF24_RXResult pipe;

uint32_t i, j, k;

// Length of received payload
static uint8_t payload_length;

#define DEMO_RX_SINGLE      1 // Single address receiver (1 pipe)
#define DEMO_RX_MULTI       0 // Multiple address receiver (3 pipes)
#define DEMO_RX_SOLAR       0 // Solar temperature sensor receiver
#define DEMO_TX_SINGLE      0 // Single address transmitter (1 pipe)
#define DEMO_TX_MULTI       0 // Multiple address transmitter (3 pipes)
#define DEMO_RX_SINGLE_ESB  0 // Single address receiver with Enhanced ShockBurst (1 pipe)
#define DEMO_TX_SINGLE_ESB  0 // Single address transmitter with Enhanced ShockBurst (1 pipe)


// Kinda foolproof :)
#if ((DEMO_RX_SINGLE + DEMO_RX_MULTI + DEMO_RX_SOLAR + DEMO_TX_SINGLE + DEMO_TX_MULTI + DEMO_RX_SINGLE_ESB + DEMO_TX_SINGLE_ESB) != 1)
#error "Define only one DEMO_xx, use the '1' value"
#endif


#if ((DEMO_TX_SINGLE) || (DEMO_TX_MULTI) || (DEMO_TX_SINGLE_ESB))

// Helpers for transmit mode demo

// Timeout counter (depends on the CPU speed)
// Used for not stuck waiting for IRQ
#define nRF24_WAIT_TIMEOUT         (uint32_t)0x000FFFFF

// Result of packet transmission
typedef enum {
    nRF24_TX_ERROR = (uint8_t) 0x00, // Unknown error
    nRF24_TX_SUCCESS,                // Packet has been transmitted successfully
    nRF24_TX_TIMEOUT,                // It was timeout during packet transmit
    nRF24_TX_MAXRT                   // Transmit failed with maximum auto retransmit count
} nRF24_TXResult;

nRF24_TXResult tx_res;

// Function to transmit data packet
// input:
//   pBuf - pointer to the buffer with data to transmit
//   length - length of the data buffer in bytes
// return: one of nRF24_TX_xx values
nRF24_TXResult nRF24_TransmitPacket(uint8_t *pBuf, uint8_t length) {
    volatile uint32_t wait = nRF24_WAIT_TIMEOUT;
    uint8_t status;

    // Deassert the CE pin (in case if it still high)
    nRF24_CE_L();

    // Transfer a data from the specified buffer to the TX FIFO
    nRF24_WritePayload(pBuf, length);

    // Start a transmission by asserting CE pin (must be held at least 10us)
    nRF24_CE_H();

    // Poll the transceiver status register until one of the following flags will be set:
    //   TX_DS  - means the packet has been transmitted
    //   MAX_RT - means the maximum number of TX retransmits happened
    // note: this solution is far from perfect, better to use IRQ instead of polling the status
    do {
        status = nRF24_GetStatus();
        if (status & (nRF24_FLAG_TX_DS | nRF24_FLAG_MAX_RT)) {
            break;
        }
    } while (wait--);

    // Deassert the CE pin (Standby-II --> Standby-I)
    nRF24_CE_L();

    if (!wait) {
        // Timeout
        return nRF24_TX_TIMEOUT;
    }

    // Check the flags in STATUS register
//	UART_SendStr("[");
//	UART_SendHex8(status);
//	UART_SendStr("] ");

    // Clear pending IRQ flags
    nRF24_ClearIRQFlags();

    if (status & nRF24_FLAG_MAX_RT) {
        // Auto retransmit counter exceeds the programmed maximum limit (FIFO is not removed)
        return nRF24_TX_MAXRT;
    }

    if (status & nRF24_FLAG_TX_DS) {
        // Successful transmission
        return nRF24_TX_SUCCESS;
    }

    // Some banana happens, a payload remains in the TX FIFO, flush it
    nRF24_FlushTX();

    return nRF24_TX_ERROR;
}

#endif // DEMO_TX_




int runRadio(void) {

//    HAL_I2S_Receive_DMA(&hi2s2, bufferIn, BUFFER_LENGTH);

    nRF24_CE_L();

    nRF24_Check();
    nRF24_Init();
    payload_length = 8;

/***************************************************************************/

#if (DEMO_RX_SINGLE)

    // This is simple receiver with one RX pipe:
      //   - pipe#1 address: '0xE7 0x1C 0xE3'
      //   - payload: 5 bytes
      //   - RF channel: 115 (2515MHz)
      //   - data rate: 250kbps (minimum possible, to increase reception reliability)
      //   - CRC scheme: 2 byte

      // The transmitter sends a 5-byte packets to the address '0xE7 0x1C 0xE3' without Auto-ACK (ShockBurst disabled)

      // Disable ShockBurst for all RX pipes
      nRF24_DisableAA(0xFF);

      // Set RF channel
      nRF24_SetRFChannel(115);

      // Set data rate
      nRF24_SetDataRate(nRF24_DR_2Mbps);

      // Set CRC scheme
      nRF24_SetCRCScheme(nRF24_CRC_2byte);

      // Set address width, its common for all pipes (RX and TX)
      nRF24_SetAddrWidth(3);

      // Configure RX PIPE#1
      static const uint8_t nRF24_ADDR[] = { 0xE7, 0x1C, 0xE3 };
      nRF24_SetAddr(nRF24_PIPE1, nRF24_ADDR); // program address for RX pipe #1
      nRF24_SetRXPipe(nRF24_PIPE1, nRF24_AA_OFF, payload_length*2); // Auto-ACK: disabled, payload length: 5 bytes

      // Set operational mode (PRX == receiver)
      nRF24_SetOperationalMode(nRF24_MODE_RX);

      // Wake the transceiver
      nRF24_SetPowerMode(nRF24_PWR_UP);

      // Put the transceiver to the RX mode
      nRF24_CE_H();

      HAL_I2S_Transmit_DMA(&hi2s2, nRF24_payload, payload_length);

      // The main loop
      while (1) {
          //
          // Constantly poll the status of the RX FIFO and get a payload if FIFO is not empty
          //
          // This is far from best solution, but it's ok for testing purposes
          // More smart way is to use the IRQ pin :)
          //
//          HAL_StatusTypeDef transmit = HAL_I2S_Transmit(&hi2s2, testBugffer, 4, 2000);
          if (nRF24_GetStatus_RXFIFO() != nRF24_STATUS_RXFIFO_EMPTY) {
              // Get a payload from the transceiver
              uint8_t realLength = static_cast<uint8_t>(payload_length * 2);
              pipe = nRF24_ReadPayload((uint8_t*)nRF24_payload, &realLength);
              // Clear all pending IRQ flags
              nRF24_ClearIRQFlags();

          }
      }

#endif // DEMO_RX_SINGLE

/***************************************************************************/

#if (DEMO_RX_MULTI)

    // This is simple receiver with multiple RX pipes:
      //   - pipe#0 address: "WBC"
      //   - pipe#0 payload: 11 bytes
      //   - pipe#1 address: '0xE7 0x1C 0xE3'
      //   - pipe#1 payload: 5 bytes
      //   - pipe#4 address: '0xE7 0x1C 0xE6' (this is pipe#1 address with different last byte)
      //   - pipe#4 payload: 32 bytes (the maximum payload length)
      //   - RF channel: 115 (2515MHz)
      //   - data rate: 250kbps (minimum possible, to increase reception reliability)
      //   - CRC scheme: 2 byte

      // The transmitter sends packets of different length to the three different logical addresses,
      // cycling them one after another, that packets comes to different pipes (0, 1 and 4)

      // Disable ShockBurst for all RX pipes
      nRF24_DisableAA(0xFF);

      // Set RF channel
      nRF24_SetRFChannel(115);

      // Set data rate
      nRF24_SetDataRate(nRF24_DR_250kbps);

      // Set CRC scheme
      nRF24_SetCRCScheme(nRF24_CRC_2byte);

      // Set address width, its common for all pipes (RX and TX)
      nRF24_SetAddrWidth(3);

      // Configure RX PIPE#0
      static const uint8_t nRF24_ADDR0[] = { 'W', 'B', 'C' };
      nRF24_SetAddr(nRF24_PIPE0, nRF24_ADDR0); // program address for RX pipe #0
      nRF24_SetRXPipe(nRF24_PIPE0, nRF24_AA_OFF, 11); // Auto-ACK: disabled, payload length: 11 bytes

      // Configure RX PIPE#1
      static const uint8_t nRF24_ADDR1[] = { 0xE7, 0x1C, 0xE3 };
      nRF24_SetAddr(nRF24_PIPE1, nRF24_ADDR1); // program address for RX pipe #1
      nRF24_SetRXPipe(nRF24_PIPE1, nRF24_AA_OFF, 5); // Auto-ACK: disabled, payload length: 5 bytes

      // Configure RX PIPE#4
      static const uint8_t nRF24_ADDR4[] = { 0xE6 };
      nRF24_SetAddr(nRF24_PIPE4, nRF24_ADDR4); // program address for RX pipe #4
      nRF24_SetRXPipe(nRF24_PIPE4, nRF24_AA_OFF, 32); // Auto-ACK: disabled, payload length: 32 bytes

      // Set operational mode (PRX == receiver)
      nRF24_SetOperationalMode(nRF24_MODE_RX);

      // Wake the transceiver
      nRF24_SetPowerMode(nRF24_PWR_UP);

      // Put the transceiver to the RX mode
      nRF24_CE_H();


      // The main loop
      while (1) {
          //
          // Constantly poll the status of the RX FIFO and get a payload if FIFO is not empty
          //
          // This is far from best solution, but it's ok for testing purposes
          // More smart way is to use the IRQ pin :)
          //
          if (nRF24_GetStatus_RXFIFO() != nRF24_STATUS_RXFIFO_EMPTY) {
              // Get a payload from the transceiver
              pipe = nRF24_ReadPayload(nRF24_payload, &payload_length);

              // Clear all pending IRQ flags
              nRF24_ClearIRQFlags();

              // Print a payload contents to UART
              UART_SendStr("RCV PIPE#");
              UART_SendInt(pipe);
              UART_SendStr(" PAYLOAD:>");
              UART_SendBufHex((char *)nRF24_payload, payload_length);
              UART_SendStr("<\r\n");
          }
      }

#endif // DEMO_RX_MULTI

/***************************************************************************/

#if (DEMO_RX_SOLAR)

    // This part is to receive data packets from the old solar-powered temperature sensor

      // Set RF channel
      nRF24_SetRFChannel(110);

      // Set data rate
      nRF24_SetDataRate(nRF24_DR_1Mbps);

      // Set CRC scheme
      nRF24_SetCRCScheme(nRF24_CRC_2byte);

      // Set address width, its common for all pipes (RX and TX)
      nRF24_SetAddrWidth(5);

      // Configure RX PIPE#0
#define RX_PAYLOAD 18
      // That address written here in reverse order because the old device that
      // transmits data uses old nRF24 "library" with errors :)
      static const uint8_t nRF24_ADDR[] = { 'T', 'k', 'l', 'o', 'W' };
      nRF24_SetAddr(nRF24_PIPE0, nRF24_ADDR); // program pipe address
      nRF24_SetRXPipe(nRF24_PIPE0, nRF24_AA_ON, RX_PAYLOAD); // Auto-ACK: enabled, payload length: 18 bytes

      // Configure TX PIPE address, this must be done for Auto-ACK (a.k.a. ShockBurst)
      // The address of TX PIPE must be same as it configured on the transmitter side
      nRF24_SetAddr(nRF24_PIPETX, nRF24_ADDR);

      // Set TX power to maximum (for more reliable Auto-ACK)
      nRF24_SetTXPower(nRF24_TXPWR_0dBm);

      // Set operational mode (PRX == receiver)
      nRF24_SetOperationalMode(nRF24_MODE_RX);

      // Wake the transceiver
      nRF24_SetPowerMode(nRF24_PWR_UP);

      // Put the transceiver to the RX mode
      nRF24_CE_H();


      int16_t temp;
      uint16_t vrefint;
      uint16_t LSI_freq;
      uint8_t TR1, TR2, TR3;
      uint8_t DR1, DR2, DR3;
      uint8_t hours, minutes, seconds;
      uint8_t day, month, year;

      // The main loop
      while (1) {
          if (nRF24_GetStatus_RXFIFO() != nRF24_STATUS_RXFIFO_EMPTY) {
              // Get a payload from the transceiver
              pipe = nRF24_ReadPayload(nRF24_payload, &payload_length);

              // Clear all pending IRQ flags
              nRF24_ClearIRQFlags();

              // Print a payload contents to UART
              UART_SendStr("RX=["); UART_SendBufHex((char *)nRF24_payload, payload_length);
              UART_SendStr("] CRC=(");
              UART_SendHex8(nRF24_payload[payload_length - 1]);
              UART_SendStr(")\r\nTemperature: ");
              temp = (nRF24_payload[0] << 8) | nRF24_payload[1];
              if (temp < 0) {
                  temp *= -1;
                  UART_SendChar('-');
              } else {
                  UART_SendChar('+');
              }
              UART_SendInt(temp / 10); UART_SendChar('.');
              temp %= 10;
              UART_SendInt(temp % 10); UART_SendStr("C\r\n");

              UART_SendStr("Packet: #");
              UART_SendInt((uint32_t)((nRF24_payload[2] << 24) | (nRF24_payload[3] << 16) | (nRF24_payload[4] << 8) | (nRF24_payload[5])));
              UART_SendStr("\r\n");

              vrefint = (nRF24_payload[6] << 8) + nRF24_payload[7];
              UART_SendStr("Vcc: ");
              UART_SendInt(vrefint / 100);
              UART_SendChar('.');
              UART_SendInt0(vrefint % 100);
              UART_SendStr("V\r\n");

              LSI_freq = (nRF24_payload[14] << 8) + nRF24_payload[15];
              UART_SendStr("LSI: ");
              UART_SendInt(LSI_freq);
              UART_SendStr("Hz\r\nOBSERVE_TX:\r\n\t");
              UART_SendHex8(nRF24_payload[16] >> 4);
              UART_SendStr(" pckts lost\r\n\t");
              UART_SendHex8(nRF24_payload[16] & 0x0F);
              UART_SendStr(" retries\r\n");

              TR1 = nRF24_payload[8];
              TR2 = nRF24_payload[9];
              TR3 = nRF24_payload[10];
              DR1 = nRF24_payload[11];
              DR2 = nRF24_payload[12];
              DR3 = nRF24_payload[13];
              seconds = ((TR1 >> 4) * 10) + (TR1 & 0x0F);
              minutes = ((TR2 >> 4) * 10) + (TR2 & 0x0F);
              hours   = (((TR3 & 0x30) >> 4) * 10) + (TR3 & 0x0F);
              day   = ((DR1 >> 4) * 10) + (DR1 & 0x0F);
              //dow   = DR2 >> 5;
              month = (((DR2 & 0x1F) >> 4) * 10) + (DR2 & 0x0F);
              year  = ((DR3 >> 4) * 10) + (DR3 & 0x0F);

              UART_SendStr("Uptime: ");
              UART_SendInt0(hours);
              UART_SendChar(':');
              UART_SendInt0(minutes);
              UART_SendChar(':');
              UART_SendInt0(seconds);
              UART_SendChar(' ');
              UART_SendInt0(day);
              UART_SendChar('.');
              UART_SendInt0(month);
              UART_SendStr(".20");
              UART_SendInt0(year);
              UART_SendStr("\r\n");
          }
      }
#endif // DEMO_RX_SOLAR

/***************************************************************************/

#if (DEMO_TX_SINGLE)

    // This is simple transmitter (to one logic address):
    //   - TX address: '0xE7 0x1C 0xE3'
    //   - payload: 5 bytes
    //   - RF channel: 115 (2515MHz)
    //   - data rate: 250kbps (minimum possible, to increase reception reliability)
    //   - CRC scheme: 2 byte

    // The transmitter sends a 5-byte packets to the address '0xE7 0x1C 0xE3' without Auto-ACK (ShockBurst disabled)

    // Disable ShockBurst for all RX pipes
    nRF24_DisableAA(0xFF);

    // Set RF channel
    nRF24_SetRFChannel(115);

    // Set data rate
    nRF24_SetDataRate(nRF24_DR_2Mbps);

    // Set CRC scheme
    nRF24_SetCRCScheme(nRF24_CRC_2byte);

    // Set address width, its common for all pipes (RX and TX)
    nRF24_SetAddrWidth(3);

    // Configure TX PIPE
    static const uint8_t nRF24_ADDR[] = {0xE7, 0x1C, 0xE3};
    nRF24_SetAddr(nRF24_PIPETX, nRF24_ADDR); // program TX address

    // Set TX power (maximum)
    nRF24_SetTXPower(nRF24_TXPWR_0dBm);

    // Set operational mode (PTX == transmitter)
    nRF24_SetOperationalMode(nRF24_MODE_TX);

    // Clear any pending IRQ flags
    nRF24_ClearIRQFlags();

    // Wake the transceiver
    nRF24_SetPowerMode(nRF24_PWR_UP);


    // The main loop
    j = 0;
//    int tx_res = nRF24_TransmitPacket((uint8_t*)&bufferIn, BUFFER_LENGTH*2);

  while (1) {

      HAL_StatusTypeDef receive = HAL_I2S_Receive(&hi2s2, nRF24_payload, 4, 2000);
      int tx_res = nRF24_TransmitPacket((uint8_t*)&nRF24_payload, static_cast<uint8_t>(payload_length * 2));
    switch (tx_res) {
      case nRF24_TX_SUCCESS:
        break;
      case nRF24_TX_TIMEOUT:
        break;
      case nRF24_TX_MAXRT:
        break;
      default:
        break;
    }

  }

#endif // DEMO_TX_SINGLE

/***************************************************************************/

#if (DEMO_TX_MULTI)

    // This is simple transmitter (to multiple logic addresses):
      //   - TX addresses and payload lengths:
      //       'WBC', 11 bytes
      //       '0xE7 0x1C 0xE3', 5 bytes
      //       '0xE7 0x1C 0xE6', 32 bytes
      //   - RF channel: 115 (2515MHz)
      //   - data rate: 250kbps (minimum possible, to increase reception reliability)
      //   - CRC scheme: 2 byte

      // The transmitter sends a data packets to the three logic addresses without Auto-ACK (ShockBurst disabled)
      // The payload length depends on the logic address

      // Disable ShockBurst for all RX pipes
      nRF24_DisableAA(0xFF);

      // Set RF channel
      nRF24_SetRFChannel(115);

      // Set data rate
      nRF24_SetDataRate(nRF24_DR_250kbps);

      // Set CRC scheme
      nRF24_SetCRCScheme(nRF24_CRC_2byte);

      // Set address width, its common for all pipes (RX and TX)
      nRF24_SetAddrWidth(3);

      // Set TX power (maximum)
      nRF24_SetTXPower(nRF24_TXPWR_0dBm);

      // Set operational mode (PTX == transmitter)
      nRF24_SetOperationalMode(nRF24_MODE_TX);

      // Clear any pending IRQ flags
      nRF24_ClearIRQFlags();

      // Wake the transceiver
      nRF24_SetPowerMode(nRF24_PWR_UP);

      static const uint8_t nRF24_ADDR0[] = { 'W', 'B', 'C' };
      static const uint8_t nRF24_ADDR1[] = { 0xE7, 0x1C, 0xE3 };
      static const uint8_t nRF24_ADDR2[] = { 0xE7, 0x1C, 0xE6 };

      // The main loop
      j = 0; pipe = 0;
      while (1) {
          // Logic address
          UART_SendStr("ADDR#");
          UART_SendInt(pipe);

          // Configure the TX address and payload length
          switch (pipe) {
              case 0:
                  // addr #1
                  nRF24_SetAddr(nRF24_PIPETX, nRF24_ADDR0);
                  payload_length = 11;
                  break;
              case 1:
                  // addr #2
                  nRF24_SetAddr(nRF24_PIPETX, nRF24_ADDR1);
                  payload_length = 5;
                  break;
              case 2:
                  // addr #3
                  nRF24_SetAddr(nRF24_PIPETX, nRF24_ADDR2);
                  payload_length = 32;
                  break;
              default:
                  break;
          }

          // Prepare data packet
          for (i = 0; i < payload_length; i++) {
              nRF24_payload[i] = j++;
              if (j > 0x000000FF) j = 0;
          }

          // Print a payload
          UART_SendStr(" PAYLOAD:>");
          UART_SendBufHex((char *)nRF24_payload, payload_length);
          UART_SendStr("< ... TX: ");

          // Transmit a packet
          tx_res = nRF24_TransmitPacket(nRF24_payload, payload_length);
          switch (tx_res) {
              case nRF24_TX_SUCCESS:
                  UART_SendStr("OK");
                  break;
              case nRF24_TX_TIMEOUT:
                  UART_SendStr("TIMEOUT");
                  break;
              case nRF24_TX_MAXRT:
                  UART_SendStr("MAX RETRANSMIT");
                  break;
              default:
                  UART_SendStr("ERROR");
                  break;
          }
          UART_SendStr("\r\n");

          // Proceed to next address
          pipe++;
          if (pipe > 2) {
              pipe = 0;
          }

          // Wait ~0.5s
          Delay_ms(500);
      }

#endif // DEMO_TX_MULTI

/***************************************************************************/

#if (DEMO_RX_SINGLE_ESB)

    // This is simple receiver with Enhanced ShockBurst:
      //   - RX address: 'ESB'
      //   - payload: 10 bytes
      //   - RF channel: 40 (2440MHz)
      //   - data rate: 2Mbps
      //   - CRC scheme: 2 byte

      // The transmitter sends a 10-byte packets to the address 'ESB' with Auto-ACK (ShockBurst enabled)

      // Set RF channel
      nRF24_SetRFChannel(40);

      // Set data rate
      nRF24_SetDataRate(nRF24_DR_2Mbps);

      // Set CRC scheme
      nRF24_SetCRCScheme(nRF24_CRC_2byte);

      // Set address width, its common for all pipes (RX and TX)
      nRF24_SetAddrWidth(3);

      // Configure RX PIPE
      static const uint8_t nRF24_ADDR[] = { 'E', 'S', 'B' };
      nRF24_SetAddr(nRF24_PIPE1, nRF24_ADDR); // program address for pipe
      nRF24_SetRXPipe(nRF24_PIPE1, nRF24_AA_ON, 10); // Auto-ACK: enabled, payload length: 10 bytes

      // Set TX power for Auto-ACK (maximum, to ensure that transmitter will hear ACK reply)
      nRF24_SetTXPower(nRF24_TXPWR_0dBm);

      // Set operational mode (PRX == receiver)
      nRF24_SetOperationalMode(nRF24_MODE_RX);

      // Clear any pending IRQ flags
      nRF24_ClearIRQFlags();

      // Wake the transceiver
      nRF24_SetPowerMode(nRF24_PWR_UP);

      // Put the transceiver to the RX mode
      nRF24_CE_H();


      // The main loop
      while (1) {
          //
          // Constantly poll the status of the RX FIFO and get a payload if FIFO is not empty
          //
          // This is far from best solution, but it's ok for testing purposes
          // More smart way is to use the IRQ pin :)
          //
          if (nRF24_GetStatus_RXFIFO() != nRF24_STATUS_RXFIFO_EMPTY) {
              // Get a payload from the transceiver
              pipe = nRF24_ReadPayload(nRF24_payload, &payload_length);

              // Clear all pending IRQ flags
              nRF24_ClearIRQFlags();

              // Print a payload contents to UART
              UART_SendStr("RCV PIPE#");
              UART_SendInt(pipe);
              UART_SendStr(" PAYLOAD:>");
              UART_SendBufHex((char *)nRF24_payload, payload_length);
              UART_SendStr("<\r\n");
          }
      }

#endif // DEMO_RX_SINGLE_ESB

/***************************************************************************/

#if (DEMO_TX_SINGLE_ESB)

    // This is simple transmitter with Enhanced ShockBurst (to one logic address):
      //   - TX address: 'ESB'
      //   - payload: 10 bytes
      //   - RF channel: 40 (2440MHz)
      //   - data rate: 2Mbps
      //   - CRC scheme: 2 byte

      // The transmitter sends a 10-byte packets to the address 'ESB' with Auto-ACK (ShockBurst enabled)

      // Set RF channel
      nRF24_SetRFChannel(40);

      // Set data rate
      nRF24_SetDataRate(nRF24_DR_2Mbps);

      // Set CRC scheme
      nRF24_SetCRCScheme(nRF24_CRC_2byte);

      // Set address width, its common for all pipes (RX and TX)
      nRF24_SetAddrWidth(3);

      // Configure TX PIPE
      static const uint8_t nRF24_ADDR[] = { 'E', 'S', 'B' };
      nRF24_SetAddr(nRF24_PIPETX, nRF24_ADDR); // program TX address
      nRF24_SetAddr(nRF24_PIPE0, nRF24_ADDR); // program address for pipe#0, must be same as TX (for Auto-ACK)

      // Set TX power (maximum)
      nRF24_SetTXPower(nRF24_TXPWR_0dBm);

      // Configure auto retransmit: 10 retransmissions with pause of 2500s in between
      nRF24_SetAutoRetr(nRF24_ARD_2500us, 10);

      // Enable Auto-ACK for pipe#0 (for ACK packets)
      nRF24_EnableAA(nRF24_PIPE0);

      // Set operational mode (PTX == transmitter)
      nRF24_SetOperationalMode(nRF24_MODE_TX);

      // Clear any pending IRQ flags
      nRF24_ClearIRQFlags();

      // Wake the transceiver
      nRF24_SetPowerMode(nRF24_PWR_UP);


      // Some variables
      uint32_t packets_lost = 0; // global counter of lost packets
      uint8_t otx;
      uint8_t otx_plos_cnt; // lost packet count
      uint8_t otx_arc_cnt; // retransmit count


      // The main loop
      payload_length = 10;
      j = 0;
      while (1) {
          // Prepare data packet
          for (i = 0; i < payload_length; i++) {
              nRF24_payload[i] = j++;
              if (j > 0x000000FF) j = 0;
          }

          // Print a payload
          UART_SendStr("PAYLOAD:>");
          UART_SendBufHex((char *)nRF24_payload, payload_length);
          UART_SendStr("< ... TX: ");

          // Transmit a packet
          tx_res = nRF24_TransmitPacket(nRF24_payload, payload_length);
          otx = nRF24_GetRetransmitCounters();
          otx_plos_cnt = (otx & nRF24_MASK_PLOS_CNT) >> 4; // packets lost counter
          otx_arc_cnt  = (otx & nRF24_MASK_ARC_CNT); // auto retransmissions counter
          switch (tx_res) {
              case nRF24_TX_SUCCESS:
                  UART_SendStr("OK");
                  break;
              case nRF24_TX_TIMEOUT:
                  UART_SendStr("TIMEOUT");
                  break;
              case nRF24_TX_MAXRT:
                  UART_SendStr("MAX RETRANSMIT");
                  packets_lost += otx_plos_cnt;
                  nRF24_ResetPLOS();
                  break;
              default:
                  UART_SendStr("ERROR");
                  break;
          }
          UART_SendStr("   ARC=");
          UART_SendInt(otx_arc_cnt);
          UART_SendStr(" LOST=");
          UART_SendInt(packets_lost);
          UART_SendStr("\r\n");

          // Wait ~0.5s
          Delay_ms(500);
      }


#endif // DEMO_TX_SINGLE_ESB

}


void HAL_I2S_RxCpltCallback(I2S_HandleTypeDef *hi2s) {
    /* Prevent unused argument(s) compilation warning */
//    UNUSED(hi2s);
    /* NOTE : This function Should not be modified, when the callback is needed,
              the HAL_I2S_RxCpltCallback could be implemented in the user file
     */
}


void HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s) {
    /* Prevent unused argument(s) compilation warning */
//    UNUSED(hi2s);
    /* NOTE : This function Should not be modified, when the callback is needed,
              the HAL_I2S_RxCpltCallback could be implemented in the user file
     */
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_I2C1_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_I2S2_Init();
  MX_SPI3_Init();

  /* Initialize interrupts */
  MX_NVIC_Init();
  /* USER CODE BEGIN 2 */


//    display.begin(SSD1306_SWITCHCAPVCC, 0x3D);
//    display.clearDisplay();

//    EncoderInputSource encoderInputSource(TIM1);
//    KeyboardInputSource keyboardInputSource(GPIOB, GPIO_PIN_14);

//    menuScreen.addInputSource(&encoderInputSource);
//    menuScreen.addInputSource(&keyboardInputSource);
//
//    bootScreen.addInputSource(&keyboardInputSource);

//    navigationController.push(&bootScreen);

//    menuScreen.setType(bootScreen.getType());
//    navigationController.push(&menuScreen);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
//    HAL_TIM_Encoder_Start_IT(&htim1, TIM_CHANNEL_ALL);
//    HAL_TIM_Base_Start_IT(&htim2);

//    HAL_I2S_Receive_DMA(&hi2s2, bufferIn, BUFFER_LENGTH);


    runRadio();

//    HAL_I2S_Transmit_DMA(&hi2s2, bufferTest, TEST_BUFFER_LENGTH);

    while (1) {
    }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /**Initializes the CPU, AHB and APB busses clocks 
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /**Initializes the CPU, AHB and APB busses clocks 
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_I2S2;
  PeriphClkInit.I2s2ClockSelection = RCC_I2S2CLKSOURCE_SYSCLK;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief NVIC Configuration.
  * @retval None
  */
static void MX_NVIC_Init(void)
{
  /* TIM1_CC_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(TIM1_CC_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(TIM1_CC_IRQn);
  /* TIM2_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(TIM2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(TIM2_IRQn);
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    while (1) {
    }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{ 
  /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
