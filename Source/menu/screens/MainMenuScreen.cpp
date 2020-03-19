//
// Created by jetbrains on 20/07/2018.
//

#include <common/Localization.h>
#include "menu/screens/MainMenuScreen.h"
#include "menu/screens/FreqScreen.h"
#include "menu/screens/VolumeScreen.h"
#include <menu/screens/AudioSettingsScreen.h>
#include <common/Settings.h>

MainMenuScreen::MainMenuScreen(Adafruit_SSD1306 *graphics) : MenuScreen(graphics)
{
  MenuItem *miRadio = new MenuItem(ID_RADIO);
  miRadio->click = [this]() -> void {
    auto *controller = dynamic_cast<NavigationController *>(getNavigationController());
    auto *screen = new FreqScreen(getGraphics());
    screen->setInputSources(this->getInputSources());
    controller->push(screen);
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
    this->getGraphics()->print(" = ");
    switch (settings.mode)
    {
      case RX:
        this->getGraphics()->print("RX");
        break;
      case TX:
        this->getGraphics()->print("TX");
        break;
    }
  };
  addMenuItem(miMode);
  MenuItem *miAudio = new MenuItem(ID_AUDIO);
  miAudio->click = [this]() -> void {
    auto *controller = dynamic_cast<NavigationController *>(getNavigationController());
    auto *screen = new AudioSettingsScreen(getGraphics());
    screen->setInputSources(this->getInputSources());
    controller->push(screen);

  };
  addMenuItem(miAudio);
  MenuItem *miMute = new MenuItem(ID_MUTE);
  miMute->click = [miMute]() -> void {
    miMute->toggle();
  };
  miMute->change = [this](bool fwd) -> void {
    settings.mute = fwd;
  };
  miMute->render = [this]() -> void {
    this->getGraphics()->print(" = ");
    this->getGraphics()->print(settings.mute ? "ON" : "OFF");
  };
  addMenuItem(miMute);
  addMenuItem(new MenuItem(ID_ABOUT));
}

void MainMenuScreen::onLongClick()
{
}