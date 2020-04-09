//
// Created by jetbrains on 19.03.2020.
//

#include <common/Localization.h>
#include <common/Settings.h>
#include <common/Globals.h>
#include <drivers/ak4954aen/AK4954reg.h>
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
  MenuItem *miInputGain = new MenuItem(ID_INPUT_GAIN);
  miInputGain->click = [miInputGain]()-> void {
    miInputGain->toggle();
  };
  miInputGain->change = [this](bool fwd) -> void {
    uint8_t speed = 1;
    settings.inputGain += fwd ? (settings.inputGain < INPUT_GAIN_0DB ? speed : 0) : (settings.inputGain > INPUT_GAIN_6DB ? -speed : 0);
    codec.SetMicGain(settings.inputGain);
  };
  miInputGain->render = [this]() -> void {
    this->getGraphics()->print("=");
    uint8_t dbValue = 0;
    switch (settings.inputGain){
      case INPUT_GAIN_0DB:
        dbValue = 0;
        break;
      case INPUT_GAIN_6DB:
        dbValue = 6;
        break;
      case INPUT_GAIN_13DB:
        dbValue = 13;
        break;
      case INPUT_GAIN_20DB:
        dbValue = 20;
        break;
      case INPUT_GAIN_26DB:
        dbValue = 26;
    }
    this->getGraphics()->print(dbValue);
    this->getGraphics()->print("db");

  };
  addMenuItem(miInputGain);
  MenuItem *miInputVolume = new MenuItem(ID_INPUT_VOLUME);
  miInputVolume->click = [miInputVolume]() -> void {
    miInputVolume->toggle();
  };
  miInputVolume->change = [this](bool fwd) -> void {
    uint8_t speed = 2;
    settings.inputVolume += fwd ? (settings.inputVolume > INPUT_VOLUME_MIN_DB_VALUE ? -speed : 0) :(settings.inputVolume < INPUT_VOLUME_MAX_DB_VALUE ? speed : 0);
    codec.SetFilterPower(false);
    codec.SetInputVolume(settings.inputVolume, settings.inputVolume);
    codec.SetFilterPower(true);
  };
  miInputVolume->render = [this]() -> void {
    this->getGraphics()->print("=");
    double dbValue = INPUT_VOLUME_DB_MIN + (double)(settings.inputVolume - INPUT_VOLUME_MIN_DB_VALUE)*INPUT_VOLUME_STEP;
    this->getGraphics()->print(dbValue);
    this->getGraphics()->print("db");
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
    settings.outputVolume += fwd ? (settings.outputVolume < OUTPUT_VOLUME_MIN_DB_VALUE ? speed : 0) : (settings.outputVolume > OUTPUT_VOLUME_MAX_DB_VALUE ? -speed : 0);
    codec.SetOutputVolume(settings.outputVolume, settings.outputVolume);
  };
  miOutputVolume->render = [this]() -> void {
    this->getGraphics()->print("=");
    double dbValue = OUTPUT_VOLUME_DB_MAX - (double)settings.outputVolume*OUTPUT_VOLUME_STEP;
    this->getGraphics()->print(dbValue);
    this->getGraphics()->print("db");
  };
  addMenuItem(miOutputVolume);
  addMenuItem(new MenuItem(ID_EQ));

}

void AudioSettingsScreen::onLongClick()
{
  auto *screen = dynamic_cast<NavigationController *>(getNavigationController());
  screen->pop();
}
