//
// Created by jetbrains on 21.03.2020.
//

#ifndef MARI_GLOBALS_H
#define MARI_GLOBALS_H

#include <menu/screens/base/NavigationController.h>
#include <menu/screens/BootScreen.h>
#include <menu/screens/MainMenuScreen.h>
#include <menu/sources/SerialEncoderInputSource.h>
#include <menu/sources/EncoderInputSource.h>
#include <menu/sources/KeyboardInputSource.h>
#include <menu/sources/SerialKeyboardInputSource.h>
#include <drivers/a7190/A7190.h>
#include <drivers/Logger.h>
#include <drivers/ak4954aen/AK4954.h>
#include <menu/screens/FreqScreen.h>
#include <menu/screens/AudioSettingsScreen.h>
#include <drivers/SystemDriver.h>
#ifdef __cplusplus
extern "C" {
#endif
extern Settings settings;

extern Adafruit_SSD1306 display;
extern NavigationController nav;
extern BootScreen bootScreen;
extern MainMenuScreen menuScreen;
extern FreqScreen freqScreen;
extern AudioSettingsScreen audioSettingsScreen;

extern SerialEncoderInputSource serialEncoder;
extern EncoderInputSource realEncoder;
extern KeyboardInputSource realKeyboard;
extern SerialKeyboardInputSource serialKbd;

extern A7190 rf;
extern Logger logger;
extern AK4954 codec;

extern SystemDriver sys;
extern I2CDriver devicesBus;
#ifdef __cplusplus
}
#endif
#endif //MARI_GLOBALS_H
