//
// Created by jetbrains on 12/23/20.
//

#include "tasks.h"
#include "stm32f1xx.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"
#include <common/Globals_C.h>

#include <string>
#include <logging/LoggerRepository.h>
#include <logging/Loggers.h>
#include <task.h>
#include <common/Globals.h>
#include <spi.h>
#include <tim.h>
#include <i2s.h>
#include <usb_device.h>
#include <json/cJSON.h>
#include <usbd_cdc_if.h>
#include <usb/data/PublishSubject.h>
#include <requests/data/RequestConstants.h>
using namespace std;

void StartupTask(void *args) {
  //Init peripherals
  HAL_TIM_Encoder_Start_IT(&htim1, TIM_CHANNEL_ALL);
  MX_USB_DEVICE_Init();

  //Init queues
  encoderQueue = xQueueCreate(5, sizeof(uint8_t));
  audioQueue = xQueueCreate(10, sizeof(AudioItem));
  //Init threads
  xTaskCreate(BlinkTask, "BlinkTask", configMINIMAL_STACK_SIZE*2, nullptr, configMAX_PRIORITIES - 1, nullptr);
  xTaskCreate(TransmitReceiveTask, "TransmitReceiveTask", configMINIMAL_STACK_SIZE*4, nullptr, configMAX_PRIORITIES - 1, nullptr);
  xTaskCreate(DisplayTask, "DisplayTask", configMINIMAL_STACK_SIZE*2, nullptr, configMAX_PRIORITIES - 1, nullptr);
  xTaskCreate(ButtonTask, "ButtonTask", configMINIMAL_STACK_SIZE*2, nullptr, configMAX_PRIORITIES - 1, nullptr);

  LoggerRepository* logger = Loggers::main;

  requestsHandlerUseCase->StartListen();
  requestsHandlerUseCase->OnSaveSettings = [logger] (Settings settings){
    logger->log("save settings");
    settingsRepository->SaveSettings(settings);
  };
  requestsHandlerUseCase->OnGetSettings = [logger] {
    logger->log("get settings");
    settings = settingsRepository->ReadSettings();
    requestsHandlerUseCase->SendSettings(settings);
  };

  for (;;) {}
}

void DisplayTask(void *args) {
  BootScreen bootScreen(&display);
  MainMenuScreen menuScreen(&display);

  SerialEncoderInputSource serialEncoder;
  EncoderInputSource realEncoder(TIM1);
  KeyboardInputSource realKeyboard(BTN_ENCODER_GPIO_Port, BTN_ENCODER_Pin);
  SerialKeyboardInputSource serialKbd;

  display.setSpi(&hspi3);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3D);
  display.clearDisplay();
  display.display();
  std::vector<InputSource *> sources;
  sources.push_back(&realKeyboard);
  sources.push_back(&realEncoder);
  nav.setInputSources(sources);
  nav.push(&bootScreen);
  nav.push(&menuScreen);
  for (;;) {
    display.display();
    vTaskDelay(1000);
  }
}

void ButtonTask(void *args) {
  uint8_t dummy = 0;
  for (;;) {
    nav.itr(KEYBOARD);
    if (xQueueReceive(encoderQueue, &dummy, 0) == pdTRUE) {
      nav.itr(ENCODER);
    }
    vTaskDelay(10);
  }
}

void BlinkTask(void *args) {
  LoggerRepository* logger = Loggers::main;
  for(;;)
  {
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_11);
//    logger->log("Free heap size " + std::to_string(xPortGetFreeHeapSize()));
    HAL_Delay(100);
    osDelay(1);
  }
}

void TransmitReceiveTask(void *args) {
  LoggerRepository* logger = Loggers::main;
  rf.InitPeripherals(&hspi1, SPI1_SS_GPIO_Port, SPI1_SS_Pin);
  rf.Init();
  bool ok = rf.SelfCheck();
  logger->log("RF selfcheck: " + std::to_string(ok));
  rf.StrobeCmd(CMD_STBY);
  rf.SetCH(channel);
  rf.SetFifoLen(PACKET_LENGTH * sizeof(uint32_t));
  if (mode == TX) {
    HAL_I2S_Receive_DMA(&hi2s2, (uint16_t *) audioBuffer, DOUBLE_BUFFER_LENGTH);
  } else {
    HAL_I2S_Transmit_DMA(&hi2s2, (uint16_t *) audioBuffer, DOUBLE_BUFFER_LENGTH);
  }
  codec.SetClocksUp();
  if (mode == TX) {
    codec.Record();
  } else {
    codec.Playback();
  }
  diags.setStart(HAL_GetTick());
  diags.setPacketLength(PACKET_LENGTH);
  uint32_t MAX_MEASUREMENTS = 100;
  uint32_t measuremenets = 0;
  while (true) {
    if (mode == TX) {
      AudioItem item{};
      if (xQueueReceive(audioQueue, &item, 0) == pdTRUE) {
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
    } else {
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
      xQueueSend(audioQueue, &item, 0);
      diags.incTransferred();
    }
    diags.Update(HAL_GetTick());
  }
}