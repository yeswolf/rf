//
// Created by jetbrains on 20/07/2018.
//

#include "menu/screens/base/Screen.h"

void Screen::itr(EventType type)
{
  for (auto &&item : inputSources)
  {
    if (item->acceptableType() == type)
    {
      Event *const pEvent = item->getEvent();
      onEvent(pEvent);
    }
  }
}

void Screen::addInputSource(InputSource *source)
{
  this->inputSources.push_back(source);
}

void Screen::render()
{
  if (this->getGraphics() == NULL)
  {
    return;
  }
  this->getGraphics()->display();
}

Screen::Screen(Adafruit_SSD1306 *graphics)
{
  if (graphics == nullptr)
  {
    return;
  }
  this->graphics = graphics;
//  graphics->display();
}

void Screen::onEvent(Event *const pEvent)
{
  switch (pEvent->getType())
  {
    case KEYBOARD:
    {
      auto *event = (KeyBoardEvent *) pEvent;
      switch (event->getKeyEventType())
      {
        case KEYUP:
          onKeyUp();
          if (isDisplayed())
          {
            clear();
            render();
          }
          break;
        case KEYDOWN:
          onKeyDown();
          if (isDisplayed())
          {
            clear();
            render();
          }
          break;
      }

      break;
    }
    case ENCODER:
    {
      auto *event = (EncoderEvent *) pEvent;
      switch (event->getEncoderEventType())
      {
        case FORWARD:
          onForward();
          if (isDisplayed())
          {
            clear();
            render();
          }
          break;
        case BACKWARD:
          onBackward();
          if (isDisplayed())
          {
            clear();
            render();
          }
          break;
      }
//      if (isDisplayed())
//      {
//        clear();
//        render();
//      }
      break;
    }
  }
}

bool Screen::isDisplayed()
{
  NavigationController* controller = dynamic_cast<NavigationController *>(getNavigationController());
  return controller->getCurrentScreen() == this;
}


void Screen::clear()
{
  if (this->getGraphics() == nullptr)
  {
    return;
  }
  this->getGraphics()->clearDisplay();
}

Adafruit_SSD1306 *Screen::getGraphics()
{
  return graphics;
}

void Screen::setGraphics(Adafruit_SSD1306 *graphics)
{
  Screen::graphics = graphics;
  this->navigationController = nullptr;
}

void Screen::setNavigationController(IScreen *pController)
{
  this->navigationController = dynamic_cast<NavigationController *>(pController);
}

IScreen *Screen::getNavigationController()
{
  return this->navigationController;
}


void Screen::onKeyDown()
{
  lastTime = HAL_GetTick();
}

void Screen::onKeyUp()
{
  period = HAL_GetTick() - lastTime;
  lastTime = 0;
  if (period > 8000)
  {
    onLongClick();
  } else
  {
    onClick();
  }
}

void Screen::hide()
{
//  setNavigationController(nullptr);
}

std::vector<InputSource *> Screen::getInputSources()
{
  return inputSources;
}

void Screen::setInputSources( std::vector<InputSource *> inputSources)
{
  Screen::inputSources = inputSources;
}

