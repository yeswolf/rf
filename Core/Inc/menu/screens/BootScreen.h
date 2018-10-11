//
// Created by jetbrains on 21/07/2018.
//

#ifndef RADIO_BOOTSCREEN_H
#define RADIO_BOOTSCREEN_H

#include "base/Screen.h"

enum DeviceType {
    TRANSMITTER,
    RECEIVER,
    CONTROLLER
};


class BootScreen: public Screen
{
public:
    BootScreen(Adafruit_SSD1306 *graphics);

    void render() override;

    void onClick() override;

    void onLongClick() override;

    void onForward() override;

    void onBackward() override;

    DeviceType type;

    DeviceType getType() const;

    void setType(DeviceType type);
};



#endif //RADIO_BOOTSCREEN_H
