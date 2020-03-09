//
// Created by jetbrains on 21/07/2018.
//

#ifndef TESTS
#include <i2c.h>
#endif
#include <cstdio>
#ifdef TESTS
  #include <drivers/common/fake_config.h>
#else
#include <drivers/common/hal_config.h>
#endif
#include "BootScreen.h"
#include "MainMenuScreen.h"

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
//  for (i = 1; i < 128; i++)
//  {
//    result = HAL_I2C_IsDeviceReady(&hi2c1, (uint16_t) (i << 1), 2, 10);
//    if (result != HAL_OK) // HAL_ERROR or HAL_BUSY or HAL_TIMEOUT
//    {
//    }
//    if (result == HAL_OK)
//    {
//      switch (i)
//      {
//        //TODO: add
//      }
//      char res[11];
//      sprintf(res, "Found: 0x%X", i << 1); // Received an ACK at that address
//      getGraphics()->println(res);
//      HAL_Delay(1);
//    }
//  }

//  AK4954 codec;
//  codec.Init();
//  codec.SetClocksUp();
//  codec.Loopback();

//  I2CDriver test (&MAIN_I2C, FLASH_ADDR, false);
//  test.Send(0x00, (uint8_t *) "abcdff", 6);
//  uint8_t buf[6]= {0};
//  test.Read(0x00, buf, 6);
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
