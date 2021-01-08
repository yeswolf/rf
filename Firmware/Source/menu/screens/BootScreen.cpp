//
// Created by jetbrains on 21/07/2018.
//

#ifndef TESTS
#include <i2c.h>
#include <common/Globals.h>
#endif
#include <cstdio>
#ifdef TESTS
  #include <drivers/common/fake_config.h>
#include <common/Globals.h>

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
  getGraphics()->print("BPS: ");
  getGraphics()->println(diags.getBitsPerSecond());
  getGraphics()->print("Packets: ");
  getGraphics()->println(diags.getPacketsPerSecond());
  getGraphics()->print("Got audio: ");
  getGraphics()->println(diags.audioPackets);
  getGraphics()->print("RSSI: ");
  getGraphics()->println(diags.getRssi());
  if (diags.indicator)
  {
    getGraphics()->println("...");
  }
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