//
// Created by jetbrains on 21.03.2020.
//



#include "UI.h"

Adafruit_SSD1306 display(&hspi3);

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
Logger log(&huart2);
AK4954 codec;
