#include "menu/screens/base/NavigationController.h"
#include "IScreen.h"

void NavigationController::render()
{
  IScreen *pScreen = getCurrentScreen();
  getCurrentScreen()->clear();
  if (pScreen != nullptr)
  {
    pScreen->render();
  }
}

void NavigationController::hide()
{

}

IScreen *NavigationController::getCurrentScreen()
{
  return screenStack.back();
}

void NavigationController::itr(EventType type)
{
  if (getCurrentScreen() != nullptr)
  {
    getCurrentScreen()->itr(type);
  }
}

void NavigationController::setNavigationController(IScreen *pController)
{
}

IScreen *NavigationController::getNavigationController()
{
  return nullptr;
}

Adafruit_SSD1306 *NavigationController::getGraphics()
{
  return nullptr;
}

void NavigationController::setGraphics(Adafruit_SSD1306 *graphics)
{

}

void NavigationController::clear()
{
  IScreen *pScreen = getCurrentScreen();
  if (pScreen != nullptr)
  {
    pScreen->clear();
  }
}

void NavigationController::push(IScreen* screen)
{
  screen->setNavigationController(this);
  screen->setInputSources(this->getInputSources());
  screenStack.push_back(screen);
  render();
}

void NavigationController::pop()
{
  screenStack.pop_back();
  render();
}

std::vector<InputSource *> NavigationController::getInputSources()
{
  return inputSources;
}

void NavigationController::setInputSources( std::vector<InputSource *> inputSources)
{
  IScreen::inputSources = inputSources;
}