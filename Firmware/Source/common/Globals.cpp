//
// Created by jetbrains on 21.03.2020.
//


#ifdef TESTS
  #include <fake_config.h>
#else
#include <spi.h>
#include <usart.h>
#include <drivers/common/hal_config.h>
#include <Diags.h>
#include "stm32f1xx_hal.h"
#endif

#include "Globals.h"

Settings settings;
NavigationController nav;
Adafruit_SSD1306 display(&hspi3);
AudioSettingsScreen audioSettingsScreen(&display);
FreqScreen freqScreen(&display);
SystemDriver sys;
Diags diags;

USBSource* usbSource = new USBSource();
RequestSource *requestSource = new RequestSource(usbSource);
RequestRepository *requestRepository = new RequestRepository(requestSource);
RequestsHandlerUseCase *requestsHandlerUseCase = new RequestsHandlerUseCase(requestRepository);

I2CSource *flashSource = new I2CSource(&MAIN_I2C, FLASH_ADDR, false);
SettingsSource *settingsSource = new SettingsSource(flashSource);
SettingsRepository *settingsRepository = new SettingsRepository(settingsSource);

A7190 rf;
AK4954Source codec;
