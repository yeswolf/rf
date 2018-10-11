//
// Created by jetbrains on 21/07/2018.
//

#ifndef RADIO_VOLUMESCREEN_H
#define RADIO_VOLUMESCREEN_H


#include "menu/screens/base/Screen.h"
#include "BootScreen.h"

class VolumeScreen: public Screen
{
public:
    VolumeScreen(Adafruit_SSD1306 *graphics);

    void render() override;

    void onClick() override;

    void onLongClick() override;

    void onForward() override;

    void onBackward() override;

    uint8_t volume;

    DeviceType type;

    DeviceType getType() const;

    void setType(DeviceType type);

    uint8_t getVolume() const;

    void setVolume(uint8_t volume);

};


#endif //RADIO_VOLUMESCREEN_H
