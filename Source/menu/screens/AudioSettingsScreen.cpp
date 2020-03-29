//
// Created by jetbrains on 19.03.2020.
//

#include <common/Localization.h>
#include <common/Settings.h>
#include <common/Globals.h>
#include "AudioSettingsScreen.h"

AudioSettingsScreen::AudioSettingsScreen(Adafruit_SSD1306 *graphics) : MenuScreen(graphics)
{
  MenuItem *miInputSource = new MenuItem(ID_INPUT_SOURCE);
  miInputSource->click = [miInputSource]() -> void {
    miInputSource->toggle();
  };
  miInputSource->change = [this](bool fwd) -> void {
    settings.inputSource = fwd ? LINEIN : MIC;
  };
  miInputSource->render = [this]() -> void {
    this->getGraphics()->print(" = ");
    switch (settings.inputSource)
    {
      case LINEIN:
        this->getGraphics()->print(L(ID_LINE_IN));
        break;
      case MIC:
        this->getGraphics()->print(L(ID_MIC_IN));
        break;
    }
  };
  addMenuItem(miInputSource);
  MenuItem *miInputVolume = new MenuItem(ID_INPUT_VOLUME);
  miInputVolume->click = [miInputVolume]() -> void {
    miInputVolume->toggle();
  };
  miInputVolume->change = [this](bool fwd) -> void {
    settings.inputVolume += fwd ? -1 : 1;
    codec.SetFilterPower(false);
    codec.SetInputVolume(settings.inputVolume, settings.inputVolume);
    codec.SetFilterPower(true);
  };
  miInputVolume->render = [this]() -> void {
    this->getGraphics()->print(" = ");
    this->getGraphics()->print(settings.inputVolume);
  };
  addMenuItem(miInputVolume);
  MenuItem *miOutputSource = new MenuItem(ID_OUTPUT_SOURCE);
  miOutputSource->click = [miOutputSource]() -> void {
    miOutputSource->toggle();
  };
  miOutputSource->change = [this](bool fwd) -> void {
    settings.outputSource = static_cast<Output>((int) settings.outputSource + (fwd ? 1 : -1));
    if ((uint32_t) settings.outputSource > (uint32_t) LINEOUT)
    {
      settings.outputSource = LINEOUT;
    }
  };
  miOutputSource->render = [this]() -> void {
    this->getGraphics()->print(" = ");
    switch (settings.outputSource)
    {
      case SPEAKERS:
        this->getGraphics()->print(L(ID_SPEAKERS));
        break;
      case HEADPHONES:
        this->getGraphics()->print(L(ID_HEADPHONES));
        break;
      case LINEOUT:
        this->getGraphics()->print(L(ID_LINE_OUT));
        break;
    }
  };
  addMenuItem(miOutputSource);
  MenuItem *miOutputVolume = new MenuItem(ID_OUTPUT_VOLUME);
  miOutputVolume->click = [miOutputVolume]() -> void {
    miOutputVolume->toggle();
  };
  miOutputVolume->change = [this](bool fwd) -> void {
    uint8_t speed = 1;
    settings.outputVolume += fwd ? (settings.outputVolume < 100 ? speed : 0) : (settings.outputVolume > 0 ? -speed : 0);
//      codec.SetHeadphonesAmp(false, false);
//      codec.SetFilterPower(false);
    codec.SetHeadphonesAmp(false, false);
//    codec.SetOutputVolume(settings.outputVolume, settings.outputVolume);
//      codec.SetFilterPower(true);
//      codec.SetHeadphonesAmp(true, true);
  };
  miOutputVolume->render = [this]() -> void {
    this->getGraphics()->print(" = ");
    this->getGraphics()->print(settings.outputVolume);
  };
  addMenuItem(miOutputVolume);
  addMenuItem(new MenuItem(ID_EQ));

}

void AudioSettingsScreen::onLongClick()
{
  auto *screen = dynamic_cast<NavigationController *>(getNavigationController());
  screen->pop();
}
