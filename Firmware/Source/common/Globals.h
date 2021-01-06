//
// Created by jetbrains on 21.03.2020.
//

#ifndef RF_GLOBALS_H
#define RF_GLOBALS_H

#include <menu/screens/base/NavigationController.h>
#include <menu/screens/BootScreen.h>
#include <menu/screens/MainMenuScreen.h>
#include <menu/sources/SerialEncoderInputSource.h>
#include <menu/sources/EncoderInputSource.h>
#include <menu/sources/KeyboardInputSource.h>
#include <menu/sources/SerialKeyboardInputSource.h>
#include <drivers/a7190/A7190.h>
#include <codec/data/AK4954Source.h>
#include <menu/screens/FreqScreen.h>
#include <menu/screens/AudioSettingsScreen.h>
#include <drivers/SystemDriver.h>
#include "stm32f1xx_hal.h"
#include <spi.h>
#include <usb/data/USBSource.h>
#include <requests/data/RequestSource.h>
#include <requests/data/RequestRepository.h>
#include <requests/domain/RequestsHandlerUseCase.h>
#include "Diags.h"
#ifdef __cplusplus
extern "C" {
#endif
extern Settings settings;
extern Adafruit_SSD1306 display;
extern NavigationController nav;
extern AudioSettingsScreen audioSettingsScreen;
extern FreqScreen freqScreen;
extern Diags diags;

extern A7190 rf;
extern AK4954Source codec;

extern USBSource* usbSource;
extern RequestSource* requestSource;
extern RequestRepository* requestRepository;
extern RequestsHandlerUseCase* requestsHandlerUseCase;

extern SystemDriver sys;
extern I2CSource devicesBus;
#ifdef __cplusplus
}
#endif
#endif //RF_GLOBALS_H
