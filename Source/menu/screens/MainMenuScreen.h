//
// Created by jetbrains on 20/07/2018.
//

#ifndef RADIO_MAINMENUSCREEN_H
#define RADIO_MAINMENUSCREEN_H

#include "base/MenuScreen.h"
#include "BootScreen.h"

class MainMenuScreen : public MenuScreen
{
public:
    MainMenuScreen(Adafruit_SSD1306 *graphics);

    void onLongClick() override;
};


#endif //RADIO_MAINMENUSCREEN_H
