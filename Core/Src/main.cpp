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
#include "cmsis_os.h"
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
#include <stdbool.h>
#include <usart.h>


#ifdef __cplusplus
extern "C" {
#endif
NavigationController navigationController;
Adafruit_SSD1306 display(&hi2c1, SSD1306_I2C_ADDRESS);
BootScreen bootScreen(&display);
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
void MX_FREERTOS_Init(void);
static void MX_NVIC_Init(void);
/* USER CODE BEGIN PFP */
/* Private function prototypes -----------------------------------------------*/

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

#define BUFFER_LENGTH 125
#define PACKET_LENGTH 128

uint32_t bufferIn[BUFFER_LENGTH * 2 * 2] = {0};
uint32_t bufferOut[BUFFER_LENGTH * 2 * 2] = {0};

uint32_t packet[PACKET_LENGTH];
uint32_t packet1[PACKET_LENGTH];

uint32_t *packet_ref_1;
uint32_t *packet_ref_2;


uint32_t transferred = 0;
uint32_t transferred_real = 0;
uint32_t start = 0;
uint32_t completed = 0;
uint32_t seconds = 0;
uint32_t packetsPerSecond = 0;
uint32_t bytesPerSecond = 0;
uint32_t bitsPerSecond = 0;
uint32_t mbps = 0;
uint32_t errCnt = 0;
uint8_t channel = 200;
uint8_t rssi = 0;
uint32_t i2sCaptured = 0;
uint32_t fhcount = 0;
uint32_t shcount = 0;
enum State {
    ST_FIRST_HALF_IN_PROGRESS,
    ST_SECOND_HALF_IN_PROGRESS,
    ST_IDLE
};

State state;

/**
  * @brief  Memory Tx Transfer completed callback.
  * @param  hi2c Pointer to a I2C_HandleTypeDef structure that contains
  *                the configuration information for the specified I2C.
  * @retval None
  */
__weak void HAL_I2C_MemTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
  /* Prevent unused argument(s) compilation warning */
display.Finish();
  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_I2C_MemTxCpltCallback can be implemented in the user file
   */
}

/**
  * @brief  Memory Rx Transfer completed callback.
  * @param  hi2c Pointer to a I2C_HandleTypeDef structure that contains
  *                the configuration information for the specified I2C.
  * @retval None
  */
__weak void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
  /* Prevent unused argument(s) compilation warning */
  display.Finish();

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_I2C_MemRxCpltCallback can be implemented in the user file
   */
}


void HAL_I2S_RxCpltCallback(I2S_HandleTypeDef *hi2s)
{
  for (uint32_t i = BUFFER_LENGTH; i < BUFFER_LENGTH*2; ++i) {
    packet_ref_2[i-BUFFER_LENGTH] = bufferIn[i * 2];
  }
  packet_ref_2[125] = transferred;
  i2sCaptured++;
  shcount++;
  state = ST_FIRST_HALF_IN_PROGRESS;
}

void HAL_I2S_RxHalfCpltCallback(I2S_HandleTypeDef *hi2s)
{
  for (uint32_t i = 0; i < BUFFER_LENGTH; ++i) {
    packet_ref_1[i] = bufferIn[i * 2];
  }
  packet_ref_1[125] = transferred;
  i2sCaptured++;
  fhcount++;
  state = ST_SECOND_HALF_IN_PROGRESS;
}

void HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s)
{
  for (uint32_t i = BUFFER_LENGTH; i < BUFFER_LENGTH*2; ++i) {
    bufferOut[i * 2] = packet_ref_2[i - BUFFER_LENGTH];
    bufferOut[i * 2 + 1] = packet_ref_2[i - BUFFER_LENGTH];
  }
  transferred = packet_ref_2[125];
  i2sCaptured++;
  shcount++;
  state = ST_FIRST_HALF_IN_PROGRESS;
}


void HAL_I2S_TxHalfCpltCallback(I2S_HandleTypeDef *hi2s)
{
  for (uint32_t i = 0; i < BUFFER_LENGTH; ++i) {
    bufferOut[i * 2] = packet_ref_1[i];
    bufferOut[i * 2 + 1] = packet_ref_1[i];
  }
  transferred = packet_ref_1[125];
  i2sCaptured++;
  fhcount++;
  state = ST_SECOND_HALF_IN_PROGRESS;
}
void HAL_I2S_ErrorCallback(I2S_HandleTypeDef *hi2s){

}

__weak void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
  rf.getSpi()->Finish();
}

__weak void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
  rf.getSpi()->Finish();
}

__weak void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
  rf.getSpi()->Finish();
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  rf.Finish();
}

#define TRANSMIT 1
uint32_t previousTransferred = 0;
void TestSendReceive()
{
  uint32_t start = HAL_GetTick();
  uint32_t errors = 0;
  i2sCaptured = 0;
  packet_ref_1 = packet;
  packet_ref_2 = packet1;
  uint32_t lastI2SRxCount = 0;
  uint32_t lastState = 0;
  uint32_t lastFhCount = 0;
  uint32_t lastShCount = 0;
  uint32_t cnt = 0;
  errCnt = 0;
  while (true) {
    uint32_t delta = i2sCaptured - lastI2SRxCount;
    lastI2SRxCount = i2sCaptured;
    lastState = state;
#if TRANSMIT
    rf.StrobeCmd(CMD_TFR);
    switch (state){

      case ST_FIRST_HALF_IN_PROGRESS:
        if (lastFhCount == fhcount) {
          continue;
        }
        rf.WriteFIFO((uint8_t *) packet_ref_2, sizeof(packet));
        lastFhCount = fhcount;
        break;
      case ST_SECOND_HALF_IN_PROGRESS:
        if (lastShCount == shcount) {
          continue;
        }
        rf.WriteFIFO((uint8_t *) packet_ref_1, sizeof(packet));
        lastShCount = shcount;
        break;
      case ST_IDLE:
        break;
    }
    transferred++;

    rf.StrobeCmd(CMD_TX);
    rf.Start();
    rf.Wait();
    // uint32_t delta = i2sCaptured - lastI2SRxCount;
    // if(delta > 1){
    //   continue;
    // }
#else
    rf.StrobeCmd(CMD_RFR);
    rf.StrobeCmd(CMD_RX);
    rf.Start();
    rf.Wait();
    // if(cnt == 0){
    //   rf.ReadFIFO((uint8_t *) packet_ref_2, sizeof(packet));
    //   cnt++;
    // }else if(cnt == 1){
    //   rf.ReadFIFO((uint8_t *) packet_ref_1, sizeof(packet));
    //   cnt++;
    // }
    if(cnt == 2){
      cnt = 0;
      // HAL_I2S_DMAStop(&hi2s3);
      // HAL_I2S_Transmit_DMA(&hi2s3, (uint16_t *) bufferOut, BUFFER_LENGTH * 2 * 2);
    }

    switch (state){

      case ST_FIRST_HALF_IN_PROGRESS:
        // if (lastFhCount == fhcount) {
        //   continue;
        // }
        rf.ReadFIFO((uint8_t *) packet_ref_2, sizeof(packet));
        lastFhCount = fhcount;
        cnt++;
        break;
      case ST_SECOND_HALF_IN_PROGRESS:
        // if (lastShCount == shcount) {
        //   continue;
        // }
        rf.ReadFIFO((uint8_t *) packet_ref_1, sizeof(packet));
        lastShCount = shcount;
        cnt++;
        break;
      case ST_IDLE:
        break;
    }
    previousTransferred = transferred;

    // rssi = rf.ReadRSSI();
    transferred = packet[125];
    errCnt += (transferred - previousTransferred - 1);
#endif

    uint32_t ms = HAL_GetTick() - start;
     seconds = ms / 1000;
     packetsPerSecond = transferred / seconds;
     bytesPerSecond = 512 * packetsPerSecond;
     bitsPerSecond = 8 * bytesPerSecond;
     mbps = bitsPerSecond / 1024 / 1024;
    if (seconds > 10) {
      uint32_t actuallErrors = errors;
      mbps = bitsPerSecond / 1024 / 1024;
    }
  }
}

void TestStream( void *pvParameters )
{
  HAL_I2S_Receive_DMA(&hi2s2, (uint16_t *) bufferIn, BUFFER_LENGTH * 2);
  HAL_I2S_Transmit_DMA(&hi2s3, (uint16_t *) bufferOut, BUFFER_LENGTH * 2);
  while (true) {
    for (int i = 0; i < BUFFER_LENGTH; ++i) {
      uint32_t value = bufferIn[i * 2];
      bufferOut[i * 2] = value;
      bufferOut[i * 2+1] = bufferIn[i*2+1];
    }
    transferred++;
    if (HAL_GetTick() - start > 1000) {
      transferred++;
    }
  }
}
void DisplayTask( void *pvParameters ){
  display.begin(SSD1306_SWITCHCAPVCC, 0x3D);
  display.clearDisplay();
  display.display();

  navigationController.push(&bootScreen);

  for (;;) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.print("Transferred: ");
    display.println(transferred);
    display.print("Per sec: ");
    display.println(packetsPerSecond);
    display.print("I2S per sec: ");
    display.println(i2sCaptured / seconds);
    display.print("fh sh");
    display.print(fhcount / seconds);
    display.print(" ");
    display.println(shcount / seconds);
    display.print("Bit per sec: ");
    display.println(bitsPerSecond);
    display.print("Errors: ");
    display.println(errCnt);
    display.display();


    vTaskDelay(100);
  }
  vTaskDelete(NULL);
}
void TransmitReceiveTask( void *pvParameters ){


  rf.InitPeripherals(&hspi1, SPI1_SS_GPIO_Port, SPI1_SS_Pin/*, SPI1_GIO2_GPIO_Port, SPI1_GIO2_Pin*/);
  rf.Init();

  bool ok = rf.SelfCheck();
  rf.StrobeCmd(CMD_STBY);
  rf.SetCH(channel);
  rf.SetFifoLen(sizeof(packet));
  rf.rtx_state = IDLE_TXRX;
#if TRANSMIT
  start = HAL_GetTick();
  HAL_I2S_Receive_DMA(&hi2s2, (uint16_t *) bufferIn, BUFFER_LENGTH * 2 * 2);
  start = HAL_GetTick();
#else
  HAL_I2S_Transmit_DMA(&hi2s3, (uint16_t *) bufferOut, BUFFER_LENGTH * 2 * 2);
#endif

  TestSendReceive();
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
  MX_SPI1_Init();
  MX_I2S3_Init();
  MX_I2S2_Init();
  /* Initialize interrupts */
  MX_NVIC_Init();
  MX_FREERTOS_Init();
  /* USER CODE BEGIN 2 */
  xTaskCreate(DisplayTask, "DisplayTask", 128, NULL, configMAX_PRIORITIES-11, NULL);
  xTaskCreate(TransmitReceiveTask, "TransmitReceiveTask", 128, NULL, configMAX_PRIORITIES-10, NULL);
  // xTaskCreate(TestStream, "TestStream", 128, NULL, configMAX_PRIORITIES-10, NULL);
  /* USER CODE END 2 */

  /* Call init function for freertos objects (in freertos.c) */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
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

  /** Initializes the CPU, AHB and APB busses clocks 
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
  /** Initializes the CPU, AHB and APB busses clocks 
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
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_I2S2|RCC_PERIPHCLK_I2S3;
  PeriphClkInit.I2s2ClockSelection = RCC_I2S2CLKSOURCE_SYSCLK;
  PeriphClkInit.I2s3ClockSelection = RCC_I2S3CLKSOURCE_SYSCLK;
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
  HAL_NVIC_SetPriority(TIM1_CC_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(TIM1_CC_IRQn);
  /* TIM2_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(TIM2_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(TIM2_IRQn);
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM3 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM3) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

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
#ifdef __cplusplus
}
#endif
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
