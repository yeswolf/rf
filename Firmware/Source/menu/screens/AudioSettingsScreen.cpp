//
// Created by jetbrains on 19.03.2020.
//

#include <settings/data/Settings.h>
#include <common/Globals.h>
#include <codec/data/AK4954reg.h>
#include <common/Localization.h>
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
    this->getGraphics()->print(L(ID_EQ));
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
  miInputGain->click = [miInputGain]() -> void {
    miInputGain->toggle();
  };
  miInputGain->change = [this](bool fwd) -> void {
    uint8_t speed = 1;
    settings.inputGain += fwd ? (settings.inputGain < DB26 ? speed : 0) : (settings.inputGain > DB0 ? -speed : 0);

  };
  miInputGain->render = [this]() -> void {
    this->getGraphics()->print(L(ID_EQ));
    uint8_t dbValue = 0;
    switch (settings.inputGain)
    {
      case DB0:
        dbValue = 0;
        break;
      case DB6:
        dbValue = 6;
        break;
      case DB13:
        dbValue = 13;
        break;
      case DB20:
        dbValue = 20;
        break;
      case DB26:
        dbValue = 26;
    }
    this->getGraphics()->print(dbValue);
    this->getGraphics()->print(L(ID_DB));
  };
  miInputGain->saved = [this]() -> void {
    uint8_t value = DB0;
    switch (settings.inputGain)
    {
      case DB0:
        value = INPUT_GAIN_0DB;
        break;
      case DB6:
        value = INPUT_GAIN_6DB;
        break;
      case DB13:
        value = INPUT_GAIN_13DB;
        break;
      case DB20:
        value = INPUT_GAIN_20DB;
        break;
      case DB26:
        value = INPUT_GAIN_26DB;
        break;
    }
    codec.SetMicGain(value);
  };

  addMenuItem(miInputGain);
  MenuItem *miInputVolume = new MenuItem(ID_INPUT_VOLUME);
  miInputVolume->click = [miInputVolume]() -> void {
    miInputVolume->toggle();
  };
  miInputVolume->change = [this](bool fwd) -> void {
    uint8_t speed = 2;
    settings.inputVolume += fwd ? (settings.inputVolume < INPUT_VOLUME_MAX_DB_VALUE ? speed : 0) : (
        settings.inputVolume > INPUT_VOLUME_MIN_DB_VALUE ? -speed : 0);
    codec.SetInputVolume(settings.inputVolume, settings.inputVolume);
  };
  miInputVolume->render = [this]() -> void {
    this->getGraphics()->print(L(ID_EQ));
    double dbValue =
        INPUT_VOLUME_DB_MIN + (double) (settings.inputVolume - INPUT_VOLUME_MIN_DB_VALUE) * INPUT_VOLUME_STEP;
    this->getGraphics()->print(dbValue);
    this->getGraphics()->print(L(ID_DB));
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
    this->getGraphics()->print(L(ID_EQ));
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
    settings.outputVolume += fwd ? (settings.outputVolume > OUTPUT_VOLUME_MAX_DB_VALUE ? -speed : 0) : (
        settings.outputVolume < OUTPUT_VOLUME_MIN_DB_VALUE ? speed : 0);
    codec.SetOutputVolume(settings.outputVolume, settings.outputVolume);
  };
  miOutputVolume->render = [this]() -> void {
    this->getGraphics()->print(L(ID_EQ));
    double dbValue = OUTPUT_VOLUME_DB_MAX - (double) settings.outputVolume * OUTPUT_VOLUME_STEP;
    this->getGraphics()->print(dbValue);
    this->getGraphics()->print(L(ID_DB));
  };
  addMenuItem(miOutputVolume);
  addMenuItem(new MenuItem(ID_EQUALIZER));

}

void AudioSettingsScreen::onLongClick()
{
  auto *screen = dynamic_cast<NavigationController *>(getNavigationController());
  screen->pop();
}
