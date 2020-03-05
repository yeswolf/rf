//
// Created by jetbrains on 21/07/2018.
//

#include <i2c.h>
#include <cstdio>
#include <drivers/I2CDriver.h>
#include <drivers/ak4954aen/AK4954.h>
#include "menu/screens/BootScreen.h"
#include "menu/screens/MainMenuScreen.h"

BootScreen::BootScreen(Adafruit_SSD1306 *graphics) : Screen(graphics) {

}

void BootScreen::render()
{

  getGraphics()->setTextColor(WHITE);
  getGraphics()->setCursor(0, 0);
  getGraphics()->println("Booting2...");
  getGraphics()->println("Started scanning...");
  uint8_t i;
  HAL_StatusTypeDef result;
  uint8_t y = 0;
  for (i = 1; i < 128; i++)
  {
    result = HAL_I2C_IsDeviceReady(&hi2c1, (uint16_t) (i << 1), 2, 10);
    if (result != HAL_OK) // HAL_ERROR or HAL_BUSY or HAL_TIMEOUT
    {
    }
    if (result == HAL_OK)
    {
      switch (i)
      {
        //TODO: add
      }
      char res[11];
      sprintf(res, "Found: 0x%X", i << 1); // Received an ACK at that address
      getGraphics()->println(res);
      HAL_Delay(1);
    }
  }

  AK4954 codec;
  codec.Init();
  codec.SetClocksUp();
  codec.Loopback();

//beep
//  codec.Beep(false);
//  codec.SetBeepContinuous(false);
//  codec.SetBeepFrequency(0x10);
//  codec.SetBeepOnTime(0b11111111);
//  codec.SetBeepOffTime(0b11111111);
//  codec.SetBeepRepeatCount(0b00000011);
//  codec.SetBeepVolume(0b00010101);
//
//  codec.SetBeepAmp(true);
//  codec.SetHeadphonesAmp(true, true);
//
//
//  codec.Beep(true);
//  codec.SetBeepVolume(0b00010100);
//  codec.SetBeepFrequency(0);
//  codec.SetBeepFrequency(1);
//  codec.SetBeepFrequency(2);
//  codec.SetBeepFrequency(3);
//  codec.SetBeepFrequency(4);
//  codec.SetBeepContinuous(false);
//
//  codec.Beep(false);
//  codec.SetBeepAmp(false);
//  codec.SetHeadphonesAmp(false, false);

  getGraphics()->println("Fihished");
  Screen::render();
}

void BootScreen::onClick() {
    auto *pScreen = dynamic_cast<NavigationController *>(getNavigationController());
    pScreen->push(new MainMenuScreen(getGraphics()));
    hide();
}


void BootScreen::onLongClick() {

}

void BootScreen::onForward() {

}

void BootScreen::onBackward() {

}

DeviceType BootScreen::getType() const {
    return type;
}

void BootScreen::setType(DeviceType type) {
    BootScreen::type = type;
}
