//
// Created by jetbrains on 21/07/2018.
//

#ifndef RADIO_NAVIGATIONCONTROLLER_H
#define RADIO_NAVIGATIONCONTROLLER_H

#include <vector>
#include "IScreen.h"

class NavigationController : public IScreen {
private:
  std::vector<IScreen *> screenStack;
public:
  std::vector<InputSource *> getInputSources() override;

  void setInputSources(std::vector<InputSource *> inputSources) override;

  void push(IScreen *screen);

  void pop();

  IScreen *getCurrentScreen();

  void render() override;

  void itr(EventType type) override;

  void setNavigationController(IScreen *pController) override;

  IScreen *getNavigationController() override;

  Adafruit_SSD1306 *getGraphics() override;

  void setGraphics(Adafruit_SSD1306 *graphics) override;

  void clear() override;

  void hide() override;
};

#endif //RADIO_NAVIGATIONCONTROLLER_H
