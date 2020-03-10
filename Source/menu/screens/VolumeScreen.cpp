//
// Created by jetbrains on 21/07/2018.
//

#include <audio.h>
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

    switch (getType()) {
        case TRANSMITTER:
//            volume = kt0803m_get_pga();
            break;
        case RECEIVER:
//            volume = rda5807_GetVolume(&hi2c1);
            break;
        case CONTROLLER:
            break;
    }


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
    switch (getType()) {
        case TRANSMITTER:
//            volume = kt0803m_get_pga();
//            kt0803m_set_pga(volume + 1);
            break;
        case RECEIVER: {
//            volume = rda5807_GetVolume(&hi2c1);
//            rda5807_SetVolume(&hi2c1, volume + 1);
        }
            break;
        case CONTROLLER:
            break;
    }

}

void VolumeScreen::onBackward() {
  this->volume--;
  codec.SetMicGain(this->volume);
  switch (getType()) {
        case TRANSMITTER:
//            volume = kt0803m_get_pga();
//            kt0803m_set_pga(volume - 1);
            break;
        case RECEIVER: {
//            volume = rda5807_GetVolume(&hi2c1);
//            rda5807_SetVolume(&hi2c1, volume - 1);
        }
            break;
        case CONTROLLER:
            break;
    }
}

uint8_t VolumeScreen::getVolume() const {
    return volume;
}

void VolumeScreen::setVolume(uint8_t volume) {
    VolumeScreen::volume = volume;
}

DeviceType VolumeScreen::getType() const {
    return type;
}

void VolumeScreen::setType(DeviceType type) {
    VolumeScreen::type = type;
}
