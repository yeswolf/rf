//
// Created by jetbrains on 21/07/2018.
//

#ifndef RADIO_FREQSCREEN_H
#define RADIO_FREQSCREEN_H


#include "menu/screens/base/Screen.h"
#include "BootScreen.h"

class FreqScreen: public Screen
{
public:
    explicit FreqScreen(Adafruit_SSD1306 *graphics);

    void render() override;

    void onClick() override;

    void onLongClick() override;

    void onForward() override;

    void onBackward() override;

    uint16_t frequency;

    DeviceType type;

    DeviceType getType() const;

    void setType(DeviceType type);

    uint16_t getFrequency() const;

    void setFrequency(uint16_t frequency);

};


#endif //RADIO_FREQSCREEN_H
