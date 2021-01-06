//
// Created by jetbrains on 20/07/2018.
//

#include "menu/screens/MainMenuScreen.h"
#include "menu/screens/FreqScreen.h"
#include "menu/screens/VolumeScreen.h"
#include <menu/screens/AudioSettingsScreen.h>
#include <settings/data/Settings.h>
#include <common/Globals.h>
#include <common/Localization.h>
#include <common/Globals_C.h>

MainMenuScreen::MainMenuScreen(Adafruit_SSD1306 *graphics) : MenuScreen(graphics) {
  MenuItem *miRadio = new MenuItem(ID_RADIO);

  miRadio->click = [this]() -> void {
      NavigationController *nav = dynamic_cast<NavigationController *>(this->getNavigationController());
      nav->push(&freqScreen);
  };
  addMenuItem(miRadio);
  MenuItem *miMode = new MenuItem(ID_MODE);
  miMode->click = [miMode]() -> void {
      miMode->toggle();
  };
  miMode->change = [this](bool fwd) -> void {
      settings.mode = fwd ? RX : TX;
  };
  miMode->render = [this]() -> void {
      this->getGraphics()->print(L(ID_EQ));
      switch (settings.mode) {
        case RX:
          this->getGraphics()->print(L(ID_RX));
          break;
        case TX:
          this->getGraphics()->print(L(ID_TX));
          break;
      }
  };
  addMenuItem(miMode);
  MenuItem *miAudio = new MenuItem(ID_AUDIO);
  miAudio->click = [this]() -> void {
      NavigationController *nav = dynamic_cast<NavigationController *>(this->getNavigationController());
      nav->push(&audioSettingsScreen);
  };
  addMenuItem(miAudio);
  MenuItem *miMute = new MenuItem(ID_MUTE);
  miMute->click = [miMute]() -> void {
      miMute->toggle();
  };
  miMute->change = [this](bool fwd) -> void {
      settings.mute = fwd;
      codec.SoftMute(settings.mute);
  };
  miMute->render = [this]() -> void {
      this->getGraphics()->print(" = ");
      this->getGraphics()->print(settings.mute ? L(ID_ON) : L(ID_OFF));
  };
  addMenuItem(miMute);
  addMenuItem(new MenuItem(ID_ABOUT));
}

void MainMenuScreen::onLongClick() {
}