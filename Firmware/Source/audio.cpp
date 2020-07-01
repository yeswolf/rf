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
#include <Diags.h>
#include <usbd_cdc_if.h>
#include <json/cJSON.h>

using namespace std;
Diags diags;

void HAL_I2C_MemTxCpltCallback(I2C_HandleTypeDef *hi2c) {
    if (hi2c->Instance == I2C1) {
        codec.getI2C()->Finish();
    }
}

void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c) {
    if (hi2c->Instance == I2C1) {
        codec.getI2C()->Finish();
    }
}

void HAL_I2S_RxCpltCallback(I2S_HandleTypeDef *hi2s) {
    AudioItem newItem{};
    for (uint32_t i = BUFFER_LENGTH; i < BUFFER_LENGTH * 2; ++i) {
        newItem.packet[i - BUFFER_LENGTH] = audioBuffer[i * 2];
    }
    xQueueSendFromISR(audioQueue, &newItem, NULL);
}

void HAL_I2S_RxHalfCpltCallback(I2S_HandleTypeDef *hi2s) {
    AudioItem newItem{};
    for (uint32_t i = 0; i < BUFFER_LENGTH; ++i) {
        newItem.packet[i] = audioBuffer[i * 2];
    }
    xQueueSendFromISR(audioQueue, &newItem, NULL);
}

void HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s) {
    AudioItem item{};
    if (xQueueReceiveFromISR(audioQueue, &item, NULL) == pdTRUE) {
        for (uint32_t i = BUFFER_LENGTH; i < BUFFER_LENGTH * 2; ++i) {
            audioBuffer[i * 2] = item.packet[i - BUFFER_LENGTH];
            audioBuffer[i * 2 + 1] = item.packet[i - BUFFER_LENGTH];
        }
    }
}

void HAL_I2S_TxHalfCpltCallback(I2S_HandleTypeDef *hi2s) {
    AudioItem item{};
    if (xQueueReceiveFromISR(audioQueue, &item, NULL) == pdTRUE) {
        for (uint32_t i = 0; i < BUFFER_LENGTH; ++i) {
            audioBuffer[i * 2] = item.packet[i];
            audioBuffer[i * 2 + 1] = item.packet[i];
        }
    }
}

void HAL_I2S_ErrorCallback(I2S_HandleTypeDef *hi2s) {

}

void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi) {
    if (hspi->Instance == SPI1) {
        rf.getSpi()->Finish();
    } else {
        display.Finish();
    }
}

void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi) {
    if (hspi->Instance == SPI1) {
        rf.getSpi()->Finish();
    } else {
        display.Finish();
    }
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi) {
    if (hspi->Instance == SPI1) {
        rf.getSpi()->Finish();
    } else {
        display.Finish();
    }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    rf.Finish();
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    /* USER CODE BEGIN Callback 0 */

    /* USER CODE END Callback 0 */
    if (htim->Instance == TIM7) {
        sys.TickInc();
    }
    /* USER CODE BEGIN Callback 1 */

    /* USER CODE END Callback 1 */
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
        uint8_t dummy = 0;
        xQueueSendFromISR(encoderQueue, &dummy, NULL);
    }
}

void SerialTask(void *pvParameters) {
    for (;;) {
        serialKbd.setCommand("");
        serialEncoder.setCommand("");
        uint8_t buffer[2] = {0};
        logger.log("Enter command:");
        HAL_UART_Receive(&huart2, buffer, 2, HAL_MAX_DELAY);
        string reply(buffer, buffer + 2);
        serialEncoder.setCommand(reply);
        serialKbd.setCommand(reply);
        logger.log(reply);
        if (reply == "re") {
            HAL_NVIC_SystemReset();
        } else if (reply == "me") {
            nav.push(&menuScreen);
        } else if (reply == "up") {
            nav.itr(ENCODER);
        } else if (reply == "do") {
            nav.itr(ENCODER);
        } else if (reply == "se") {
            nav.itr(KEYBOARD);
        } else if (reply == "ba") {
            nav.pop();
        }
    }
}

void DisplayTask(void *pvParameters) {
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
    for (;;) {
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

void TransmitReceiveTask(void *pvParameters) {
    rf.InitPeripherals(&hspi1, SPI1_SS_GPIO_Port, SPI1_SS_Pin);
    rf.Init();
    bool ok = rf.SelfCheck();
    rf.StrobeCmd(CMD_STBY);
    rf.SetCH(channel);
    rf.SetFifoLen(PACKET_LENGTH * sizeof(uint32_t));
    if (mode == TX) {
        HAL_I2S_Receive_DMA(&hi2s2, (uint16_t *) audioBuffer, DOUBLE_BUFFER_LENGTH);
    } else {
        HAL_I2S_Transmit_DMA(&hi2s2, (uint16_t *) audioBuffer, DOUBLE_BUFFER_LENGTH);
    }
    settings.load();
    codec.Init();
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

void ButtonThread(void *argument) {
    uint8_t dummy = 0;
    for (;;) {
        nav.itr(KEYBOARD);
        if (xQueueReceive(encoderQueue, &dummy, 0) == pdTRUE) {
            nav.itr(ENCODER);
        }
        vTaskDelay(1000);
    }
}

/* USER CODE BEGIN PRIVATE_FUNCTIONS_IMPLEMENTATION */
void UsbTask(void *params) {
    while (pdTRUE) {
        UsbItem item;
        if (xQueueReceive(usbQueue, &item, portMAX_DELAY)) {
            switch (item.id) {
                case USB_INIT: {
                    logger.log("USB init");
                }
                    break;
                case USB_DEINIT:
                    logger.log("USB deinit");
                    break;
                case USB_RECV: {
                    std::string command = std::string(item.buffer, item.buffer + item.length);
                    if (command == "settings") {
                        cJSON *devices = cJSON_CreateArray();
                        cJSON *device = cJSON_CreateObject();
                        cJSON_AddItemToObject(device, "name", cJSON_CreateString(settings.name.c_str()));
                        cJSON_AddItemToObject(device, "mute", cJSON_CreateBool(settings.mute));
                        cJSON_AddItemToObject(device, "inputSource", cJSON_CreateNumber(settings.inputSource));
                        cJSON_AddItemToObject(device, "outputSource", cJSON_CreateNumber(settings.outputSource));
                        cJSON_AddItemToObject(device, "outputSource", cJSON_CreateNumber(settings.outputSource));
                        cJSON_AddItemToObject(device, "inputGain", cJSON_CreateNumber(settings.inputGain));
                        cJSON_AddItemToObject(device, "inputVolume", cJSON_CreateNumber(settings.inputVolume));
                        cJSON_AddItemToObject(device, "outputVolume", cJSON_CreateNumber(settings.outputVolume));
                        cJSON_AddItemToObject(device, "deviceId0", cJSON_CreateNumber(HAL_GetUIDw0()));
                        cJSON_AddItemToObject(device, "deviceId1", cJSON_CreateNumber(HAL_GetUIDw1()));
                        cJSON_AddItemToObject(device, "deviceId2", cJSON_CreateNumber(HAL_GetUIDw2()));
                        cJSON_AddItemToObject(device, "type", cJSON_CreateString("master"));
                        cJSON_AddItemToArray(devices, device);
                        char *string = cJSON_Print(devices);
                        strcat(string, "\r\n");
                        uint8_t result = CDC_Transmit_FS((uint8_t *) string, strlen(string));
                        logger.log(string);
                        delete string;
                        cJSON_Delete(devices);
                    }
                }
                    break;
            }
        }
    }
}