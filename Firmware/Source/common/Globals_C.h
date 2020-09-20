//
// Created by jetbrains on 14.06.2020.
//

#ifndef RF_GLOBALS_C_H
#define RF_GLOBALS_C_H

#include <FreeRTOS.h>
#include <queue.h>
#include <task.h>

#ifdef __cplusplus
extern "C" {
#endif
#define TX 0
#define RX 1
#define BUFFER_LENGTH 125
#define PACKET_LENGTH 125
#define CHANNELS 2
#define DOUBLE_BUFFER_LENGTH BUFFER_LENGTH * CHANNELS * 2
extern uint32_t audioBuffer[DOUBLE_BUFFER_LENGTH];
extern uint8_t channel;
extern int mode;
extern uint16_t i2cOwnAddress;
extern QueueHandle_t encoderQueue;
extern QueueHandle_t audioQueue;
extern QueueHandle_t usbQueue;
extern QueueHandle_t masterToSlaveRequestQueue;
extern QueueHandle_t masterToSlaveResponseQueue;
extern QueueHandle_t slaveToMasterRequestQueue;

extern uint8_t i2cTaskRunning;
extern uint8_t i2cTaskExited;
extern void TransmitReceiveTask(void *params);

extern void ButtonThread(void *params);

extern void DisplayTask(void *params);

extern void UsbTask(void *params);

extern void TestTask(void *params);

extern void RequestReceiveTask(void *params);

extern void RequestSendTask(void *params);

typedef struct AudioItem {
  uint32_t packet[PACKET_LENGTH];
} AudioItem;

typedef enum UsbMessageID {
  USB_INIT,
  USB_DEINIT,
  USB_RECV
} UsbMessageID;

typedef struct UsbItem {
  UsbMessageID id;
  uint8_t *buffer;
  uint32_t length;
} UsbItem;

#define MAX_REQUEST_RESPONSE_LENGTH 300
typedef struct RequestResponseItem {
  uint8_t buffer[MAX_REQUEST_RESPONSE_LENGTH];
  uint32_t length;
} RequestResponseItem;

#ifdef __cplusplus
}
#endif
#endif //RF_GLOBALS_C_H
