//
// Created by jetbrains on 2019-08-01.
//

#include <menu/screens/BootScreen.h>
#include <menu/screens/MainMenuScreen.h>
#include <i2c.h>
#include <spi.h>
#include <i2s.h>
#include <FreeRTOS.h>
#include <task.h>
#include <drivers/adafruit/Adafruit_SSD1306.h>
#include <drivers/a7190/A7190.h>

#ifdef __cplusplus
extern "C" {
#endif

NavigationController navigationController;
Adafruit_SSD1306 display(&hi2c1, SSD1306_I2C_ADDRESS);
BootScreen bootScreen(&display);
MainMenuScreen menuScreen(&display);
A7190 rf;

#define BUFFER_LENGTH 125
#define PACKET_LENGTH 125
#define CHANNELS 2
#define DOUBLE_BUFFER_LENGTH BUFFER_LENGTH * CHANNELS * 2
uint32_t audioBuffer[DOUBLE_BUFFER_LENGTH] = {0};

uint32_t packetFirst[PACKET_LENGTH];
uint32_t packetSecond[PACKET_LENGTH];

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
volatile uint32_t cndtr = 0;
enum State
{
    ST_FIRST_HALF_IN_PROGRESS,
    ST_SECOND_HALF_IN_PROGRESS,
    ST_IDLE
};

State state;
DeviceType mode;


void HAL_I2C_MemTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
  display.Finish();
}

void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
  display.Finish();
}

void HAL_I2S_RxCpltCallback(I2S_HandleTypeDef *hi2s)
{
  cndtr = hspi1.hdmatx->Instance->CNDTR;
  if (cndtr > 5) {
    cndtr++;
  }
  for (uint32_t i = BUFFER_LENGTH; i < BUFFER_LENGTH * 2; ++i) {
    packetSecond[i - BUFFER_LENGTH] = audioBuffer[i * 2];
  }
  // packetSecond[125] = transferred;
  i2sCaptured++;
  shcount++;
  state = ST_FIRST_HALF_IN_PROGRESS;
}

void HAL_I2S_RxHalfCpltCallback(I2S_HandleTypeDef *hi2s)
{
  cndtr = hspi1.hdmatx->Instance->CNDTR;
  if (cndtr > 5) {
    cndtr++;
  }
  for (uint32_t i = 0; i < BUFFER_LENGTH; ++i) {
    packetFirst[i] = audioBuffer[i * 2];
  }
  // packetFirst[125] = transferred;
  i2sCaptured++;
  fhcount++;
  state = ST_SECOND_HALF_IN_PROGRESS;
}

void HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s)
{
  state = ST_FIRST_HALF_IN_PROGRESS;
  cndtr = hspi1.hdmarx->Instance->CNDTR;
  if (cndtr > 2) {
    cndtr++;
  }
  for (uint32_t i = BUFFER_LENGTH; i < BUFFER_LENGTH * 2; ++i) {
    audioBuffer[i * 2] = packetSecond[i - BUFFER_LENGTH];
    audioBuffer[i * 2 + 1] = packetSecond[i - BUFFER_LENGTH];
  }
  // transferred = packetSecond[125];
  i2sCaptured++;
  shcount++;
}

void HAL_I2S_TxHalfCpltCallback(I2S_HandleTypeDef *hi2s)
{
  state = ST_SECOND_HALF_IN_PROGRESS;
  cndtr = hspi1.hdmarx->Instance->CNDTR;
  if (cndtr > 2) {
    cndtr++;
  }
  for (uint32_t i = 0; i < BUFFER_LENGTH; ++i) {
    audioBuffer[i * 2] = packetFirst[i];
    audioBuffer[i * 2 + 1] = packetFirst[i];
  }

  // transferred = packetFirst[125];
  i2sCaptured++;
  fhcount++;
}

void HAL_I2S_ErrorCallback(I2S_HandleTypeDef *hi2s)
{

}

void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
  rf.getSpi()->Finish();
}

void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
  rf.getSpi()->Finish();
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
  rf.getSpi()->Finish();
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  rf.Finish();
}

void DisplayTask(void *pvParameters)
{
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
    display.print("cndtr: ");
    display.println(cndtr);
    display.print("fh sh");
    display.print(fhcount / seconds);
    display.print(" ");
    display.println(shcount / seconds);
    display.print("Bit per sec: ");
    display.println(bitsPerSecond);
    display.print("Errors: ");
    display.println(errCnt);
    display.display();
    // vTaskDelay(100);
  }
}

void TransmitReceiveTask(void *pvParameters)
{
  mode = RECEIVER;
  rf.InitPeripherals(&hspi1, SPI1_SS_GPIO_Port, SPI1_SS_Pin);
  rf.Init();

  bool ok = rf.SelfCheck();
  rf.StrobeCmd(CMD_STBY);
  rf.SetCH(channel);
  rf.SetFifoLen(sizeof(packetFirst));
  rf.rtx_state = IDLE_TXRX;
  if (mode == TRANSMITTER) {
    HAL_I2S_Receive_DMA(&hi2s2, (uint16_t *) audioBuffer, DOUBLE_BUFFER_LENGTH);
  } else {
    HAL_I2S_Transmit_DMA(&hi2s3, (uint16_t *) audioBuffer, DOUBLE_BUFFER_LENGTH);
  }
  uint32_t start1 = HAL_GetTick();
  uint32_t errors = 0;
  i2sCaptured = 0;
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
    if (mode == TRANSMITTER) {
      rf.StrobeCmd(CMD_TFR);
      switch (state) {
        case ST_FIRST_HALF_IN_PROGRESS:
          if (lastFhCount == fhcount) {
            continue;
          }
          rf.WriteFIFO((uint8_t *) packetSecond, sizeof(packetFirst));
          lastFhCount = fhcount;
          break;
        case ST_SECOND_HALF_IN_PROGRESS:
          if (lastShCount == shcount) {
            continue;
          }
          rf.WriteFIFO((uint8_t *) packetFirst, sizeof(packetFirst));
          lastShCount = shcount;
          break;
        case ST_IDLE:
          break;
      }
      transferred++;
      rf.StrobeCmd(CMD_TX);
      rf.Start();
      rf.Wait();
    } else {
      rf.StrobeCmd(CMD_RFR);
      rf.StrobeCmd(CMD_RX);
      rf.Start();
      rf.Wait();
      switch (state) {
        case ST_FIRST_HALF_IN_PROGRESS:
          memset(packetSecond, 0, sizeof(packetSecond));
          rf.ReadFIFO((uint8_t *) packetSecond, sizeof(packetFirst));
          lastFhCount = fhcount;
          // transferred = packetSecond[125];
          break;
        case ST_SECOND_HALF_IN_PROGRESS:
          memset(packetFirst, 0, sizeof(packetSecond));
          rf.ReadFIFO((uint8_t *) packetFirst, sizeof(packetFirst));
          lastShCount = shcount;
          // transferred = packetFirst[125];
          break;
        case ST_IDLE:
          break;
      }
      uint32_t previousTransferred = transferred;
      errCnt += (transferred - previousTransferred - 1);
    }
    uint32_t ms = HAL_GetTick() - start1;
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

void rtos()
{
  // xTaskCreate(DisplayTask, "DisplayTask", 128, NULL, configMAX_PRIORITIES-11, NULL);
  xTaskCreate(TransmitReceiveTask, "TransmitReceiveTask", 128, NULL, configMAX_PRIORITIES - 10, NULL);
  // xTaskCreate(TestStream, "TestStream", 128, NULL, configMAX_PRIORITIES-10, NULL);
}
void nortos()
{
  TransmitReceiveTask(NULL);
}
#ifdef __cplusplus
}
#endif