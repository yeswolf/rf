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
#include <drivers/i2c_err.h>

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