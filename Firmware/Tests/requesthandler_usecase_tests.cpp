#include <requests/domain/RequestsHandlerUseCase.h>
#include <requests/data/RequestRepository.h>
#include "catch.hpp"
#include <iostream>

TEST_CASE("RequestsHanlderUseCase")
{
  USBSource *requestUsbSource = new USBSource();
  RequestSource *requestSource = new RequestSource(requestUsbSource);
  IRequestRepository *requestRepository = new RequestRepository(requestSource);
  RequestsHandlerUseCase *requestsHandlerUseCase = new RequestsHandlerUseCase(
      requestRepository);
  requestsHandlerUseCase->StartListen();
  requestsHandlerUseCase->Invoke();
  SECTION("OnGetSettings")
  {
    bool get_settings_result = false;
    requestsHandlerUseCase->OnGetSettings = [&get_settings_result]() {
      get_settings_result = true;
    };

    std::string recv_message = "{\"command\":\"getSettings\"}";

    UsbItem it = {.id = USB_RECV, .buffer = (uint8_t *) recv_message.c_str(), .length = static_cast<uint32_t>(recv_message.length())};
    requestUsbSource->Updates->OnNext(&it, false);
    REQUIRE(get_settings_result == true);
  }
  SECTION("OnSaveSettings")
  {
    bool save_settings_result = false;
    Settings result;
    requestsHandlerUseCase->OnSaveSettings = [&save_settings_result, &result](Settings settings) {
      save_settings_result = true;
      result = settings;
    };
    std::string recv_message = "{\"command\":\"saveSettings\","
                               "\"devices\":"
                               "[{"
                               "\"name\":\"1222\","
                               "\"mute\":false,"
                               "\"inputSource\":1,"
                               "\"outputSource\":1,"
                               "\"inputGain\":1,"
                               "\"inputVolume\":100,"
                               "\"outputVolume\":12,"
                               "\"deviceId0\":98303798,"
                               "\"deviceId1\":842421299,"
                               "\"deviceId2\":1460175670,"
                               "\"type\":\"master\""
                               "}]"
                               "}";

    UsbItem it = {.id = USB_RECV, .buffer = (uint8_t *) recv_message.c_str(), .length = static_cast<uint32_t>(recv_message.length())};
    requestUsbSource->Updates->OnNext(&it, false);
    REQUIRE(save_settings_result == true);
    REQUIRE(result.name == "1222");
    REQUIRE(result.mute == false);
    REQUIRE(result.inputSource == 1);
    REQUIRE(result.outputSource == 1);
    REQUIRE(result.inputGain == 1);
    REQUIRE(result.inputVolume == 100);
    REQUIRE(result.outputVolume == 12);
  }
}
