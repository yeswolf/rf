//
// Created by jetbrains on 21/07/2018.
//

#ifndef RADIO_ISCREEN_H
#define RADIO_ISCREEN_H

#include <drivers/adafruit/Adafruit_SSD1306.h>
#include <menu/Event.h>
#include <menu/sources/InputSource.h>

#define BOOT_SCREEN_ID 0
#define MAIN_MENU_SCREEN_ID 1
#define FREQUENCY_SCREEN_ID 2

class IScreen {
public:
  Adafruit_SSD1306 *graphics;
  std::vector<InputSource *> inputSources;

  virtual Adafruit_SSD1306 *getGraphics() = 0;

  virtual void setGraphics(Adafruit_SSD1306 *graphics) = 0;

  virtual void render() = 0;

  virtual void clear() = 0;

  virtual void hide() = 0;

  virtual void itr(EventType type) = 0;

  virtual void setNavigationController(IScreen *pController) = 0;

  virtual IScreen *getNavigationController() = 0;

  virtual std::vector<InputSource *> getInputSources() = 0;

  virtual void setInputSources(std::vector<InputSource *> inputSources) = 0;

};

#endif //RADIO_ISCREEN_H
