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
  cJSON_AddItemToObject(device, JF_NAME, cJSON_CreateString(s.name.c_str()));
  cJSON_AddItemToObject(device, JF_MUTE, cJSON_CreateBool(s.mute));
  cJSON_AddItemToObject(device, JF_INPUT_SOURCE, cJSON_CreateNumber(s.inputSource));
  cJSON_AddItemToObject(device, JF_OUTPUT_SOURCE, cJSON_CreateNumber(s.outputSource));
  cJSON_AddItemToObject(device, JF_INPUT_GAIN, cJSON_CreateNumber(s.inputGain));
  cJSON_AddItemToObject(device, JF_INPUT_VOLUME, cJSON_CreateNumber(s.inputVolume));
  cJSON_AddItemToObject(device, JF_OUTPUT_VOLUME, cJSON_CreateNumber(s.outputVolume));
  cJSON_AddItemToObject(device, JF_DEV_ID0, cJSON_CreateNumber(SystemDriver::GetUID0()));
  //FIXME: having 2 lines below leads to sporadic Hard_Fault. Why?
  //  cJSON_AddItemToObject(device, JF_DEV_ID1, cJSON_CreateNumber(SystemDriver::GetUID1()));
  //  cJSON_AddItemToObject(device, JF_DEV_ID2, cJSON_CreateNumber(SystemDriver::GetUID2()));
  cJSON_AddItemToObject(device, JF_TYPE, cJSON_CreateString(JV_MASTER));
  cJSON_AddItemToArray(devicesField, device);
  cJSON_AddItemToObject(json, JF_DEVICES, devicesField);
  return json;
}

Settings RequestMapper::jsonToSettings(cJSON *json)
{
  Settings settings;

  cJSON *devicesField = cJSON_GetObjectItem(json, JF_DEVICES);
  cJSON *deviceField = cJSON_GetArrayItem(devicesField, 0);
  settings.name = std::string(cJSON_GetStringValue(cJSON_GetObjectItem(deviceField, JF_NAME)));
  settings.mute = cJSON_GetNumberValue(cJSON_GetObjectItem(deviceField, JF_MUTE));
  settings.inputSource = static_cast<Input>(cJSON_GetNumberValue(cJSON_GetObjectItem(deviceField, JF_INPUT_SOURCE)));
  settings.outputSource = static_cast<Output>(cJSON_GetNumberValue(cJSON_GetObjectItem(deviceField, JF_OUTPUT_SOURCE)));
  settings.inputGain = cJSON_GetNumberValue(cJSON_GetObjectItem(deviceField, JF_INPUT_GAIN));
  settings.inputVolume = cJSON_GetNumberValue(cJSON_GetObjectItem(deviceField, JF_INPUT_VOLUME));
  settings.outputVolume = cJSON_GetNumberValue(cJSON_GetObjectItem(deviceField, JF_OUTPUT_VOLUME));
  return settings;
}
