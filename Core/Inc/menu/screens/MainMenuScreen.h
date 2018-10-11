//
// Created by jetbrains on 20/07/2018.
//

#ifndef RADIO_MAINMENUSCREEN_H
#define RADIO_MAINMENUSCREEN_H

#include "menu/screens/base/MenuScreen.h"
#include "BootScreen.h"

enum MainMenuId
{
    FREQUENCY_ID = 0,
    VOLUME_ID = 1,
    BAND_ID = 2,
    TOGGLE_MONO = 3,
    HIZ_ID = 3,
    SEEK_UP_ID = 4,
    SEEK_DOWN_ID = 5,
    MUTE_ID = 6,
};

class MainMenuScreen : public MenuScreen
{
public:
    MainMenuScreen(Adafruit_SSD1306 *graphics);

    void onClick() override;

    void onLongClick() override;

    uint8_t mute;

    DeviceType type;

    DeviceType getType() const;

    void setType(DeviceType type);

};


#endif //RADIO_MAINMENUSCREEN_H
