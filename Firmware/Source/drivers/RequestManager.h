//
// Created by jetbrains on 7/15/20.
//

#ifndef RF_REQUESTMANAGER_H
#define RF_REQUESTMANAGER_H

#include "stm32f1xx_hal.h"
#include "common/data/I2CSource.h"
#include <string>
#include <json/cJSON.h>
#include <drivers/common/hal_config.h>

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

  static uint8_t SendRequest(cJSON *request, uint32_t timeout, BusId busId, uint8_t addr = DEVICES_I2C_DEFAULT_ADDR);
};

#endif //RF_REQUESTMANAGER_H
