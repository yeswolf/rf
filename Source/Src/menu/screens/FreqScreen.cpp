//
// Created by jetbrains on 21/07/2018.
//

#include <i2c.h>
#include "menu/screens/FreqScreen.h"

FreqScreen::FreqScreen(Adafruit_SSD1306 *graphics) : Screen(graphics) {}

void FreqScreen::render() {
    this->getGraphics()->clearDisplay();
    this->getGraphics()->setCursor(0, 0);
    const int scale = 5;
    this->getGraphics()->setTextSize(scale);
    this->getGraphics()->setTextColor(WHITE);
    switch (getType()) {
        case TRANSMITTER:
            break;
        case RECEIVER:
//            frequency = rda5807_GetFreq_In100Khz(&hi2c1);
            break;
        case CONTROLLER:
            break;
    }


    this->getGraphics()->println((double) frequency / 40, 1);
    Screen::render();
}

void FreqScreen::onClick() {

}

void FreqScreen::onLongClick() {
    NavigationController *controller = dynamic_cast<NavigationController *>(getNavigationController());
    controller->pop();
}

void FreqScreen::onForward() {
    switch (getType()) {
        case TRANSMITTER:
            break;
        case RECEIVER:
        {
//            frequency = rda5807_GetFreq_In100Khz(&hi2c1) / 4;
//            rda5807_SetFreq_In100Khz(&hi2c1, (frequency + 1) * 4);
        }
            break;
        case CONTROLLER:
            break;
    }
}

void FreqScreen::onBackward() {
    switch (getType()) {
        case TRANSMITTER:
            break;
        case RECEIVER:
        {
//            frequency = rda5807_GetFreq_In100Khz(&hi2c1) / 4;
//            rda5807_SetFreq_In100Khz(&hi2c1, (frequency - 1) * 4);
        }
            break;
        case CONTROLLER:
            break;
    }

}

uint16_t FreqScreen::getFrequency() const {
    return frequency;
}

void FreqScreen::setFrequency(uint16_t frequency) {
    FreqScreen::frequency = frequency;
}

DeviceType FreqScreen::getType() const {
    return type;
}

void FreqScreen::setType(DeviceType type) {
    FreqScreen::type = type;
}
