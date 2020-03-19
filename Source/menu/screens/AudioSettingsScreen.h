//
// Created by jetbrains on 19.03.2020.
//

#ifndef MARI_AUDIOSETTINGSSCREEN_H
#define MARI_AUDIOSETTINGSSCREEN_H

#include <menu/screens/base/MenuScreen.h>

class AudioSettingsScreen : public MenuScreen{
public:
  AudioSettingsScreen(Adafruit_SSD1306 *graphics);

  void onLongClick() override;
};

#endif //MARI_AUDIOSETTINGSSCREEN_H
