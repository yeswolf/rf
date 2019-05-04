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
#include <a7190/A7190reg.h>
#include <a7190/A7190.h>
#include <menu/screens/base/NavigationController.h>
#include <adafruit/Adafruit_SSD1306.h>
#include <menu/screens/BootScreen.h>
#include <menu/screens/MainMenuScreen.h>
#include <menu/sources/EncoderInputSource.h>
#include <menu/sources/KeyboardInputSource.h>
#include <tim.h>
#include <nrf24/nrf24.h>
#include <stdbool.h>


NavigationController navigationController;
//
Adafruit_SSD1306 display(&hi2c1, SSD1306_I2C_ADDRESS);
//
BootScreen bootScreen(&display);
//
MainMenuScreen menuScreen(&display);

A7190 rf;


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

#define BUFFER_LENGTH 256
#define TEST_BUFFER_LENGTH 16

uint16_t bufferIn[BUFFER_LENGTH];
uint16_t bufferOut[BUFFER_LENGTH];
uint16_t bufferTest[TEST_BUFFER_LENGTH] = {8000, 100, 8000, 5000, 5000, 8000, 100, 8000, 8000, 100, 8000, 5000, 5000,
                                           8000, 100, 8000};
uint32_t packets = 0;
uint32_t dropped = 0;
uint32_t transferred = 0;
uint32_t start = 0;

void HAL_I2S_RxCpltCallback(I2S_HandleTypeDef *hi2s) {
    /* Prevent unused argument(s) compilation warning */
    //    UNUSED(hi2s);
    /* NOTE : This function Should not be modified, when the callback is needed,
              the HAL_I2S_RxCpltCallback could be implemented in the user file
     */
    if (rf.rtx_state == IDLE_TXRX) {

        rf.rtx_state = BUSY_TX;
        rf.WriteFIFO((uint8_t *) bufferIn, BUFFER_LENGTH * 2);
        rf.StrobeCmd(CMD_TX);
        rf.WaitUntilReady();
        rf.rtx_state = IDLE_TXRX;
    } else {
        dropped++;
    }
    transferred++;
    uint32_t cur = HAL_GetTick() - start;
    if (cur >= 1000) {
        transferred++;
    }
//    HAL_Delay(1);
}


void HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s) {
    /* Prevent unused argument(s) compilation warning */
//    UNUSED(hi2s);
    /* NOTE : This function Should not be modified, when the callback is needed,
              the HAL_I2S_RxCpltCallback could be implemented in the user file
     */
    rf.StrobeCmd(CMD_RFR);
    rf.StrobeCmd(CMD_RX);
    rf.WaitUntilReady();
    uint8_t test[512] = {0};
    rf.ReadFIFO(reinterpret_cast<uint8_t *>(bufferOut), 512);
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void) {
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
    MX_SPI1_Init();
    MX_I2S3_Init();
    MX_I2S2_Init();

    /* Initialize interrupts */
    MX_NVIC_Init();
    /* USER CODE BEGIN 2 */


    display.begin(SSD1306_SWITCHCAPVCC, 0x3D);
    display.clearDisplay();

    EncoderInputSource encoderInputSource(TIM1);
    KeyboardInputSource keyboardInputSource(GPIOB, GPIO_PIN_14);

    menuScreen.addInputSource(&encoderInputSource);
    menuScreen.addInputSource(&keyboardInputSource);
//
    bootScreen.addInputSource(&keyboardInputSource);

    navigationController.push(&bootScreen);

//    menuScreen.setType(bootScreen.getType());
//    navigationController.push(&menuScreen);
    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
//    HAL_TIM_Encoder_Start_IT(&htim1, TIM_CHANNEL_ALL);

    HAL_TIM_Base_Start_IT(&htim2);
#define TRANSMIT 0

    display.clearDisplay();
    display.setCursor(0, 0);

    display.println("Transmit mode");
    display.display();

    uint8_t channel = 120;
    uint8_t fifoLenLow = 0xFF;
    uint8_t fifoLenHigh = 0x01;

    rf.InitPeripherals(&hspi1, SPI1_SS_GPIO_Port, SPI1_SS_Pin, SPI1_GIO2_GPIO_Port, SPI1_GIO2_Pin);
    rf.Init();

    bool ok = rf.SelfCheck();
    display.println("Init passed");
    display.println(ok ? "Oper ok" : "Oper failure");
    display.display();


    rf.StrobeCmd(CMD_STBY);
    rf.SetCH(channel);
    rf.SetFifoLen(fifoLenLow, fifoLenHigh);
    rf.rtx_state = IDLE_TXRX;
#if TRANSMIT
    display.println("Transmit mode");
    display.display();
    HAL_I2S_Receive_DMA(&hi2s2, bufferIn, BUFFER_LENGTH / 2);
    display.println("ADC started");
    display.display();


    start = HAL_GetTick();
    while (1) {
    }
#else
    display.println("Receive mode");
    display.display();
    display.println("DAC started");
    display.display();
    HAL_I2S_Transmit_DMA(&hi2s3, bufferOut, BUFFER_LENGTH/2);
while (1){
}
#endif
    /*
     while (1) {
        uint8_t rxbuf[512] = {0};
        display.clearDisplay();
        display.setCursor(0, 0);
#if TRANSMIT
        display.println("Transmit mode");
        display.println("Write FIFO");
        rf.StrobeCmd(CMD_TFR);
        rf.WriteTestFIFO(512);
        rf.StrobeCmd(CMD_TX);
        rf.WaitUntilReady();
        display.println("Trasmitted");
#else
        display.println("Receive mode");
        rf.StrobeCmd(CMD_RFR);
        rf.StrobeCmd(CMD_RX);
        rf.WaitUntilReady();
        display.println("Ready to read FIFO");
        uint32_t errors = rf.ReadTestFIFO(rxbuf, 512);
        display.println("Read finished");
        display.println("errors ");
        display.println(errors);
        display.println("total ");

#endif
        display.println(packets);
        display.display();
        packets++;
        HAL_Delay(1);
    }
     */
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

    /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void) {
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
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
        Error_Handler();
    }
    /**Initializes the CPU, AHB and APB busses clocks
    */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                  | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK) {
        Error_Handler();
    }
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_I2S2 | RCC_PERIPHCLK_I2S3;
    PeriphClkInit.I2s2ClockSelection = RCC_I2S2CLKSOURCE_SYSCLK;
    PeriphClkInit.I2s3ClockSelection = RCC_I2S3CLKSOURCE_SYSCLK;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK) {
        Error_Handler();
    }
}

/**
  * @brief NVIC Configuration.
  * @retval None
  */
static void MX_NVIC_Init(void) {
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
void Error_Handler(void) {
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
void assert_failed(uint8_t *file, uint32_t line) {
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}

#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
