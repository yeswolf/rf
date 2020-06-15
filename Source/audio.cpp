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
#define PACKET_LENGTH 125
#define CHANNELS 2
#define DOUBLE_BUFFER_LENGTH BUFFER_LENGTH * CHANNELS * 2
uint32_t audioBuffer[DOUBLE_BUFFER_LENGTH] = {0};
uint8_t channel = 200;

class Diags {
private:
  uint32_t transferred = 0;
  uint32_t start = 0;
  uint32_t seconds = 0;
  uint32_t packetsPerSecond = 0;
  uint32_t bytesPerSecond = 0;
  uint32_t bitsPerSecond = 0;
  uint32_t rssi = 0;
  uint32_t mbps = 0;

public:
  uint32_t getRssi() const
  {
    return rssi;
  }

  void setRssi(uint32_t rssi)
  {
    Diags::rssi = rssi;
  }
  uint32_t getPacketsPerSecond() const
  {
    return packetsPerSecond;
  }

  void setPacketsPerSecond(uint32_t packetsPerSecond)
  {
    Diags::packetsPerSecond = packetsPerSecond;
  }

  uint32_t getBitsPerSecond() const
  {
    return bitsPerSecond;
  }

  void setBitsPerSecond(uint32_t bitsPerSecond)
  {
    Diags::bitsPerSecond = bitsPerSecond;
  }

  uint32_t getStart() const
  {
    return start;
  }

  void setStart(uint32_t start)
  {
    Diags::start = start;
  }

  uint32_t getTransferred() const
  {
    return transferred;
  }

  void setTransferred(uint32_t transferred)
  {
    Diags::transferred = transferred;
  }

  void incTransferred()
  {
    this->transferred++;
  }

  void Update(uint32_t ticks)
  {
    uint32_t msec = HAL_GetTick() - start;
    seconds = msec / 1000;
    packetsPerSecond = transferred / seconds;
    bytesPerSecond = PACKET_LENGTH * sizeof(uint32_t) * packetsPerSecond;
    bitsPerSecond = 8 * bytesPerSecond;
    mbps = bitsPerSecond / 1024 / 1024;
  }
};
Diags diags;
struct AudioItem {
  uint32_t packet[PACKET_LENGTH];
};

enum State {
  ST_FIRST_HALF_IN_PROGRESS,
  ST_SECOND_HALF_IN_PROGRESS,
  ST_IDLE
};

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
  AudioItem newItem{};
  for (uint32_t i = BUFFER_LENGTH; i < BUFFER_LENGTH * 2; ++i)
  {
    newItem.packet[i - BUFFER_LENGTH] = audioBuffer[i * 2];
  }
  xQueueSendFromISR(audioQueue, &newItem, NULL);
}

void HAL_I2S_RxHalfCpltCallback(I2S_HandleTypeDef *hi2s)
{
  AudioItem newItem{};
  for (uint32_t i = 0; i < BUFFER_LENGTH; ++i)
  {
    newItem.packet[i] = audioBuffer[i * 2];
  }
  xQueueSendFromISR(audioQueue, &newItem, NULL);
}

void HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s)
{
  AudioItem item {};
  if(xQueueReceiveFromISR(audioQueue, &item, NULL) == pdTRUE){
    for (uint32_t i = BUFFER_LENGTH; i < BUFFER_LENGTH * 2; ++i)
    {
      audioBuffer[i * 2] = item.packet[i - BUFFER_LENGTH];
      audioBuffer[i * 2 + 1] = item.packet[i - BUFFER_LENGTH];
    }
  }
}

void HAL_I2S_TxHalfCpltCallback(I2S_HandleTypeDef *hi2s)
{
  AudioItem item {};
  if(xQueueReceiveFromISR(audioQueue, &item, NULL) == pdTRUE)
  {
    for (uint32_t i = 0; i < BUFFER_LENGTH; ++i)
    {
      audioBuffer[i * 2] = item.packet[i];
      audioBuffer[i * 2 + 1] = item.packet[i];
    }
  }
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
    display.println(diags.getTransferred());
    display.print("Packs p/s: ");
    display.println(diags.getPacketsPerSecond());
    display.print("Bits p/s: ");
    display.println(diags.getBitsPerSecond());
    display.print("channel: ");
    display.println(channel);
    display.print("RSSI: ");
    display.println(diags.getRssi());
    display.print("Free: ");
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
  rf.SetFifoLen(PACKET_LENGTH * sizeof(uint32_t));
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
  } else
  {
    codec.Playback();
  }
  diags.setStart(HAL_GetTick());
  uint32_t MAX_MEASUREMENTS = 100;
  uint32_t measuremenets = 0;
  while (true)
  {
    if (mode == TX)
    {
      AudioItem item{};
      if (xQueueReceive(audioQueue, &item, NULL) == pdTRUE)
      {
//        if(measuremenets == MAX_MEASUREMENTS){
//          channel++;
//          rf.SetCH(channel);
//          measuremenets = 0;
//        }
//        if(channel == 255){
//          channel = 0;
//        }
        rf.StrobeCmd(CMD_TFR);
        rf.WriteFIFO((uint8_t *) (item.packet), PACKET_LENGTH * sizeof(uint32_t));
        rf.StrobeCmd(CMD_TX);
        rf.Start();
        rf.Wait();
//        measuremenets++;
        diags.incTransferred();
      }
    } else
    {
      AudioItem item{};
//      if(measuremenets == MAX_MEASUREMENTS){
//        channel++;
//        rf.SetCH(channel);
//        measuremenets = 0;
//      }
//      if (channel == 255)
//      {
//        channel = 0;
//      }
      rf.StrobeCmd(CMD_RFR);
      rf.StrobeCmd(CMD_RX);
      rf.Start();
      rf.Wait();
      diags.setRssi(rf.ReadRSSI());
//      measuremenets++;
      rf.ReadFIFO((uint8_t *) item.packet, PACKET_LENGTH * sizeof(uint32_t));
      xQueueSend(audioQueue, &item, NULL);
      diags.incTransferred();
    }
    diags.Update(HAL_GetTick());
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
  xTaskCreate(ButtonThread, "ButtonThread", configMINIMAL_STACK_SIZE, NULL, configMAX_PRIORITIES - 1, NULL);
  xTaskCreate(DisplayTask, "DisplayTask", 256, NULL, configMAX_PRIORITIES - 1, NULL);
}
void nortos()
{
  // TransmitReceiveTask(NULL);
  xTaskCreate(DisplayTask, "DisplayTask", 128, NULL, configMAX_PRIORITIES - 1, NULL);
}
#ifdef __cplusplus
}
#endif