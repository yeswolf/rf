//
// Created by jetbrains on 12/30/20.
//

#include "RequestMapper.h"
#include "RequestConstants.h"
#include "drivers/SystemDriver.h"
cJSON *RequestMapper::settingsToJSON(Settings s)
{
  cJSON *json = cJSON_CreateObject();

  cJSON *commandField = cJSON_CreateString(CMD_GET_SETTINGS);
  cJSON_AddItemToObject(json, JF_COMMAND, commandField);
  cJSON *devicesField = cJSON_CreateArray();
  cJSON *device = cJSON_CreateObject();
  cJSON_AddItemToObject(device, "name", cJSON_CreateString(s.name.c_str()));
  cJSON_AddItemToObject(device, "mute", cJSON_CreateBool(s.mute));
  cJSON_AddItemToObject(device, "inputSource", cJSON_CreateNumber(s.inputSource));
  cJSON_AddItemToObject(device, "outputSource", cJSON_CreateNumber(s.outputSource));
  cJSON_AddItemToObject(device, "inputGain", cJSON_CreateNumber(s.inputGain));
  cJSON_AddItemToObject(device, "inputVolume", cJSON_CreateNumber(s.inputVolume));
  cJSON_AddItemToObject(device, "outputVolume", cJSON_CreateNumber(s.outputVolume));
  cJSON_AddItemToObject(device, "deviceId0", cJSON_CreateNumber(SystemDriver::GetUID0()));
  cJSON_AddItemToObject(device, "deviceId1", cJSON_CreateNumber(SystemDriver::GetUID1()));
  cJSON_AddItemToObject(device, "deviceId2", cJSON_CreateNumber(SystemDriver::GetUID2()));
  cJSON_AddItemToObject(device, "type", cJSON_CreateString("master"));
  cJSON_AddItemToArray(devicesField, device);
  cJSON_AddItemToObject(json, JF_DEVICES, devicesField);

  return json;
}

Settings RequestMapper::jsonToSettings(cJSON *json)
{
  Settings settings;

  cJSON *devicesField = cJSON_GetObjectItem(json, JF_DEVICES);
  cJSON *deviceField = cJSON_GetArrayItem(devicesField, 0);

  settings.name = std::string(cJSON_GetStringValue(cJSON_GetObjectItem(deviceField, "name")));
  settings.mute = cJSON_GetNumberValue(cJSON_GetObjectItem(deviceField, "mute"));
  settings.inputSource = static_cast<Input>(cJSON_GetNumberValue(cJSON_GetObjectItem(deviceField, "inputSource")));
  settings.outputSource = static_cast<Output>(cJSON_GetNumberValue(cJSON_GetObjectItem(deviceField, "outputSource")));
  settings.inputGain = cJSON_GetNumberValue(cJSON_GetObjectItem(deviceField, "inputGain"));
  settings.inputVolume = cJSON_GetNumberValue(cJSON_GetObjectItem(deviceField, "inputVolume"));
  settings.outputVolume = cJSON_GetNumberValue(cJSON_GetObjectItem(deviceField, "outputVolume"));
  return settings;
}
