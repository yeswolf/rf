//
// Created by jetbrains on 2019-08-01.
//

#include <FreeRTOS.h>
#include <string>
#include <common/Globals.h>
#include <task.h>
#include <queue.h>
#include <i2s.h>
#include <cmsis_os2.h>
#include <usart.h>
#include <spi.h>
#include <i2c.h>

#ifdef __cplusplus
extern "C" {
#endif
using namespace std;
#define BUFFER_LENGTH 125
#define PACKET_LENGTH 128
#define CHANNELS 2
#define DOUBLE_BUFFER_LENGTH BUFFER_LENGTH * CHANNELS * 2
uint32_t audioBuffer[DOUBLE_BUFFER_LENGTH] = {0};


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
uint32_t totalSent = 0;
uint32_t totalCaptured = 0;
uint32_t packetIndex = 0 ;
uint32_t packetsLostInRx = 0;
uint32_t lastPacketIndexInQueue = 0;
struct AudioItem {
  uint32_t packet[PACKET_LENGTH];
  uint32_t packetNumber;
};

std::vector<AudioItem> queue(5);
#define MAX_NUM_QUEUE 30
volatile uint32_t cndtr = 0;
enum State {
  ST_FIRST_HALF_IN_PROGRESS,
  ST_SECOND_HALF_IN_PROGRESS,
  ST_IDLE
};

State state;
Mode mode = TX;
QueueHandle_t encoderQueue;
QueueHandle_t audioQueue;

void HAL_I2C_MemTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
  if (hi2c->Instance == I2C1)
  {
    codec.getI2C()->Finish();
  }
}

void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
  if (hi2c->Instance == I2C1)
  {
    codec.getI2C()->Finish();
  }
}

void HAL_I2S_RxCpltCallback(I2S_HandleTypeDef *hi2s)
{
  state = ST_FIRST_HALF_IN_PROGRESS;
  AudioItem newItem{};
  for (uint32_t i = BUFFER_LENGTH; i < BUFFER_LENGTH * 2; ++i)
  {
    newItem.packet[i - BUFFER_LENGTH] = audioBuffer[i * 2];
  }
  totalCaptured++;
  newItem.packetNumber = packetIndex;
  newItem.packet[125] = packetIndex;
  packetIndex++;
  xQueueSendFromISR(audioQueue, &newItem, NULL);
}

void HAL_I2S_RxHalfCpltCallback(I2S_HandleTypeDef *hi2s)
{
  state = ST_SECOND_HALF_IN_PROGRESS;
  AudioItem newItem{};
  for (uint32_t i = 0; i < BUFFER_LENGTH; ++i)
  {
    newItem.packet[i] = audioBuffer[i * 2];
  }
  newItem.packet[125] = packetIndex;
  newItem.packetNumber = packetIndex;
  packetIndex++;
//  totalCaptured++;
//  if (queue.size() > 4)
//  {
//    queue.clear();
//  }
//  queue.push_back(newItem);
  xQueueSendFromISR(audioQueue, &newItem, NULL);
}

void HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s)
{
  if (queue.empty())
  {
    return;
  }
  const std::vector<AudioItem>::iterator &first = queue.begin();
  for (uint32_t i = BUFFER_LENGTH; i < BUFFER_LENGTH * 2; ++i)
  {
    audioBuffer[i * 2] = first->packet[i - BUFFER_LENGTH];
    audioBuffer[i * 2 + 1] = first->packet[i - BUFFER_LENGTH];
  }
  queue.erase(first);
}

void HAL_I2S_TxHalfCpltCallback(I2S_HandleTypeDef *hi2s)
{
  if (queue.empty())
  {
    return;
  }
  const std::vector<AudioItem>::iterator &first = queue.begin();
  for (uint32_t i = 0; i < BUFFER_LENGTH; ++i)
  {
    audioBuffer[i * 2] = first->packet[i];
    audioBuffer[i * 2 + 1] = first->packet[i];
  }
  queue.erase(first);
}

void HAL_I2S_ErrorCallback(I2S_HandleTypeDef *hi2s)
{

}

void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
  if (hspi->Instance == SPI1)
  {
    rf.getSpi()->Finish();
  } else
  {
    display.Finish();
  }
}

void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
  if (hspi->Instance == SPI1)
  {
    rf.getSpi()->Finish();
  } else
  {
    display.Finish();
  }
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
  if (hspi->Instance == SPI1)
  {
    rf.getSpi()->Finish();
  } else
  {
    display.Finish();
  }

}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  rf.Finish();
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM7)
  {
    sys.TickInc();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM1)
  {
    uint8_t dummy = 0;
    xQueueSendFromISR(encoderQueue, &dummy, NULL);

  }
}

void SerialTask(void *pvParameters)
{
  for (;;)
  {
    serialKbd.setCommand("");
    serialEncoder.setCommand("");
    uint8_t buffer[2] = {0};
    logger.log("Enter command:");
    HAL_UART_Receive(&huart2, buffer, 2, HAL_MAX_DELAY);
    string reply(buffer, buffer + 2);
    serialEncoder.setCommand(reply);
    serialKbd.setCommand(reply);
    logger.log(reply);
    if (reply == "re")
    {
      HAL_NVIC_SystemReset();
    } else if (reply == "me")
    {
      nav.push(&menuScreen);
    } else if (reply == "up")
    {
      nav.itr(ENCODER);
    } else if (reply == "do")
    {
      nav.itr(ENCODER);
    } else if (reply == "se")
    {
      nav.itr(KEYBOARD);
    } else if (reply == "ba")
    {
      nav.pop();
    }
  }
}

void DisplayTask(void *pvParameters)
{
  display.setSpi(&hspi3);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3D);
  display.clearDisplay();
  display.display();
//  menuScreen.addInputSource(&serialEncoder);
//  menuScreen.addInputSource(&serialKbd);
//  menuScreen.addInputSource(&realEncoder);
//  menuScreen.addInputSource(&realKeyboard);
//  freqScreen.addInputSource(&realEncoder);
//  freqScreen.addInputSource(&realKeyboard);
//  audioSettingsScreen.addInputSource(&realEncoder);
//  audioSettingsScreen.addInputSource(&realKeyboard);
  std::vector<InputSource *> sources;
  sources.push_back(&realKeyboard);
  sources.push_back(&realEncoder);
  nav.setInputSources(sources);
  nav.push(&bootScreen);
  nav.push(&menuScreen);
  for (;;)
  {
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
    display.print("lost in rxqeue: ");
    display.println(packetsLostInRx);
    display.print("free: ");
    display.println(xPortGetFreeHeapSize());

    display.display();
    vTaskDelay(1000);
  }
}

void TransmitReceiveTask(void *pvParameters)
{
  rf.InitPeripherals(&hspi1, SPI1_SS_GPIO_Port, SPI1_SS_Pin);
  rf.Init();
  bool ok = rf.SelfCheck();
  rf.StrobeCmd(CMD_STBY);
  rf.SetCH(channel);
  rf.SetFifoLen(512);
  if (mode == TX)
  {
    HAL_I2S_Receive_DMA(&hi2s2, (uint16_t *) audioBuffer, DOUBLE_BUFFER_LENGTH);
  } else
  {
    HAL_I2S_Transmit_DMA(&hi2s2, (uint16_t *) audioBuffer, DOUBLE_BUFFER_LENGTH);
  }
  settings.load();
  codec.Init();
  codec.SetClocksUp();
  if (mode == TX)
  {
    codec.Record();
  } else {
    codec.Playback();
  }
//  codec.Loopback();
  uint32_t start1 = HAL_GetTick();
  uint32_t errors = 0;
  i2sCaptured = 0;
  uint32_t lastI2SRxCount = 0;
  uint32_t lastState = 0;
  uint32_t lastFhCount = 0;
  uint32_t lastShCount = 0;
  uint32_t cnt = 0;
  errCnt = 0;
  totalCaptured = 0;
  totalSent = 0;
  bool firstTime = true;
  queue.clear();
  while (true)
  {
    uint32_t delta = i2sCaptured - lastI2SRxCount;
    lastI2SRxCount = i2sCaptured;
    lastState = state;
    unsigned int size = queue.capacity();
    unsigned int anotherSize = queue.size();
    if (mode == TX)
    {
//      AudioItem firstElement{};
//      if (xQueueReceive(audioQueue, &firstElement, NULL) == pdTRUE)
//      {
//        size_t size = xPortGetFreeHeapSize();
//        rf.StrobeCmd(CMD_TFR);
//        if (firstElement.packetNumber != lastPacketIndexInQueue + 1)
//        {
//          packetsLostInRx++;
//        }
//        rf.WriteFIFO((uint8_t *) (firstElement.packet), 512);
//        lastPacketIndexInQueue = firstElement.packetNumber;
//        transferred++;
        rf.StrobeCmd(CMD_TX);
        rf.Start();
//        size = xPortGetFreeHeapSize();
        rf.Wait();
//      }
    } else
    {
      rf.StrobeCmd(CMD_RFR);
      rf.StrobeCmd(CMD_RX);
      rf.Start();
      rf.Wait();
      AudioItem newItem{};
      rf.ReadFIFO((uint8_t *) newItem.packet, 500);
      transferred++;
      queue.push_back(newItem);
      size_t f1 = xPortGetFreeHeapSize();

      // switch (state) {
      //   case ST_FIRST_HALF_IN_PROGRESS:
      //
      //     memset(packetSecond, 0, sizeof(packetSecond));
      //     rf.ReadFIFO((uint8_t *) packetSecond, sizeof(packetFirst));
      //     if (packetSecond[1] != 107932938) {
      //       packetSecond[1]++;
      //     }
      //     lastFhCount = fhcount;
      //     // transferred = packetSecond[125];
      //     break;
      //   case ST_SECOND_HALF_IN_PROGRESS:
      //
      //     memset(packetFirst, 0, sizeof(packetSecond));
      //     rf.ReadFIFO((uint8_t *) packetFirst, sizeof(packetFirst));
      //     lastShCount = shcount;
      //     // transferred = packetFirst[125];
      //     break;
      //   case ST_IDLE:
      //     break;
      // }
      uint32_t previousTransferred = transferred;
      errCnt += (transferred - previousTransferred - 1);
    }
    uint32_t ms = HAL_GetTick() - start1;
    seconds = ms / 1000;
    packetsPerSecond = transferred / seconds;
    bytesPerSecond = 512 * packetsPerSecond;
    bitsPerSecond = 8 * bytesPerSecond;
    mbps = bitsPerSecond / 1024 / 1024;
    if (seconds > 10)
    {
      uint32_t actuallErrors = errors;
      mbps = bitsPerSecond / 1024 / 1024;
    }
  }
}

void ButtonThread(void *argument)
{

  uint8_t dummy = 0;
  for (;;)
  {
    nav.itr(KEYBOARD);
    if (xQueueReceive(encoderQueue, &dummy, NULL) == pdTRUE)
    {
      nav.itr(ENCODER);
    }
    vTaskDelay(1000);
  }
}

void queues()
{
  encoderQueue = xQueueCreate(5, sizeof(uint8_t));
  audioQueue = xQueueCreate(10, sizeof(AudioItem));
}

void rtos()
{
  xTaskCreate(TransmitReceiveTask, "TransmitReceiveTask", 512 * 2, NULL, configMAX_PRIORITIES - 1, NULL);
//  xTaskCreate(ButtonThread, "ButtonThread", configMINIMAL_STACK_SIZE, NULL, configMAX_PRIORITIES - 1, NULL);
//  xTaskCreate(DisplayTask, "DisplayTask", configMINIMAL_STACK_SIZE, NULL, configMAX_PRIORITIES - 1, NULL);
  size_t freeHeapSize = xPortGetFreeHeapSize();
}
void nortos()
{
  // TransmitReceiveTask(NULL);
  xTaskCreate(DisplayTask, "DisplayTask", 128, NULL, configMAX_PRIORITIES - 1, NULL);
}
#ifdef __cplusplus
}
#endif