//
// Created by jetbrains on 21/07/2018.
//

#include <common/Globals.h>
#include "menu/screens/VolumeScreen.h"

VolumeScreen::VolumeScreen(Adafruit_SSD1306 *graphics) : Screen(graphics) {
  this->volume = 0;
}

void VolumeScreen::render() {
    this->getGraphics()->clearDisplay();
    this->getGraphics()->setCursor(0, 0);
    const int scale = 5;
    this->getGraphics()->setTextSize(scale);
    this->getGraphics()->setTextColor(WHITE);
    this->getGraphics()->println(volume);
    Screen::render();
}

void VolumeScreen::onClick() {

}

void VolumeScreen::onLongClick() {
    NavigationController *controller = dynamic_cast<NavigationController *>(getNavigationController());
    controller->pop();
}

void VolumeScreen::onForward() {
  this->volume++;
  codec.SetMicGain(this->volume);
}

void VolumeScreen::onBackward() {
  this->volume--;
  codec.SetMicGain(this->volume);
}

uint8_t VolumeScreen::getVolume() const {
    return volume;
}

void VolumeScreen::setVolume(uint8_t volume) {
    VolumeScreen::volume = volume;
}