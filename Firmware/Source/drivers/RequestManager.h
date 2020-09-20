//
// Created by jetbrains on 7/15/20.
//

#ifndef RF_REQUESTMANAGER_H
#define RF_REQUESTMANAGER_H

#include "stm32f1xx_hal.h"
#include "I2CDriver.h"
#include <string>
#include <json/cJSON.h>
#include <drivers/common/hal_config.h>
#include <common/Globals_C.h>

#define MAX_I2C_PAYLOAD_LENGTH 300
#define REQUEST_START 137
#define REQUEST_END 138
#define MAX_ERRORS_PER_REQUEST 1000

typedef enum RequestCommand {
  REQUEST_GET_SETTINGS,
  REQUEST_CHANGE_DEVICE_ADDRESS,
  REQUEST_PUSH_SETTINGS,
  REQUEST_PING
} RequestCommand;
typedef enum BusId {
  BUS_USB,
  BUS_I2C
} BusId ;

class RequestManager {
public:
  static cJSON* CreateCommand(RequestCommand cmd, const char* payloadName = nullptr, cJSON* payload = nullptr);

  static cJSON *CreateChangeDeviceAddressRequest(uint8_t newAddress);

  static cJSON *CreatePingRequest();

  static cJSON *CreatePingResponse();

  static cJSON* CreateSettingsRequest();

  static cJSON* CreateGetSettingsResponse();

  static uint8_t SendRequest(cJSON *request, uint32_t timeout, BusId busId, bool slave = false, uint8_t addr = DEVICES_I2C_DEFAULT_ADDR);

  static void SendRequestToQueue(cJSON *request, QueueHandle_t queue);

  static void SendMasterToSlaveRequest(cJSON *request);

  static void SendSlaveToMasterRequest(cJSON *request);

  static cJSON *GetResponseFromQueue(QueueHandle_t queue);

  static cJSON *GetMasterToSlaveResponse();

  static cJSON *GetSlaveToMasterResponse();
};

#endif //RF_REQUESTMANAGER_H
