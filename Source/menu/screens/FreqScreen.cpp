//
// Created by jetbrains on 21/07/2018.
//

#include "menu/screens/FreqScreen.h"

FreqScreen::FreqScreen(Adafruit_SSD1306 *graphics) : Screen(graphics)
{
  this->frequency = 0;

}

void FreqScreen::render()
{
  this->getGraphics()->clearDisplay();
  this->getGraphics()->setCursor(0, 0);
  this->getGraphics()->setTextSize(5);
  this->getGraphics()->setTextColor(WHITE);
  this->getGraphics()->println((double) frequency, 1);
  Screen::render();
}

void FreqScreen::onClick()
{

}

void FreqScreen::onLongClick()
{
  NavigationController *controller = dynamic_cast<NavigationController *>(getNavigationController());
  controller->pop();
}

void FreqScreen::onForward()
{
  frequency++;
}

void FreqScreen::onBackward()
{
  frequency--;

}

uint16_t FreqScreen::getFrequency() const
{
  return frequency;
}

void FreqScreen::setFrequency(uint16_t frequency)
{
  FreqScreen::frequency = frequency;
}
