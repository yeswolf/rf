//
// Created by jetbrains on 20/07/2018.
//

#ifndef RADIO_MENUSCREEN_H
#define RADIO_MENUSCREEN_H

#include <menu/MenuItem.h>
#include "Screen.h"

class MenuScreen : public Screen {
public:
  MenuScreen(Adafruit_SSD1306 *graphics);

  void render() override;

  void onForward() override;

  void onBackward() override;

  void addMenuItem(MenuItem *item);

  int selectedIndex;

  std::vector<MenuItem *> items;

  void onClick() override;

};

#endif //RADIO_MENUSCREEN_H
