//
// Created by jetbrains on 21.03.2020.
//


#ifdef TESTS
  #include <fake_config.h>
#else
#include <spi.h>
#include <usart.h>
#include <drivers/common/hal_config.h>
#include "stm32f1xx_hal.h"
#endif

#include "Globals.h"

Settings settings;

Adafruit_SSD1306 display(&hspi3);
SystemDriver sys;

NavigationController nav;
BootScreen bootScreen(&display);
MainMenuScreen menuScreen(&display);
FreqScreen freqScreen(&display);
AudioSettingsScreen audioSettingsScreen(&display);

SerialEncoderInputSource serialEncoder;
EncoderInputSource realEncoder(TIM1);
KeyboardInputSource realKeyboard(BTN_ENCODER_GPIO_Port, BTN_ENCODER_Pin);
SerialKeyboardInputSource serialKbd;

A7190 rf;
Logger logger(&huart2);
AK4954 codec;
I2CDriver devicesBus(&DEVICES_I2C, DEVICES_I2C_DEFAULT_ADDR, false);
