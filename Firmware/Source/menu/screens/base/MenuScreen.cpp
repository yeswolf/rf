//
// Created by jetbrains on 20/07/2018.
//

#include <common/Localization.h>
#include "menu/screens/base/MenuScreen.h"

void MenuScreen::render()
{
  MenuItem *selectedItem = this->items[this->selectedIndex];
  this->getGraphics()->setTextSize(1);
  this->getGraphics()->setTextColor(WHITE);
  uint8_t y = 0;
  this->endIndex = startIndex + fmin((int) items.size(), DEFAULT_ITEMS_COUNT);
  if (this->selectedIndex > endIndex - 1)
  {
    this->startIndex++;
    this->endIndex++;
  }
  if (this->selectedIndex < startIndex)
  {
    this->startIndex--;
    this->endIndex--;
  }
  for (int i = startIndex; i < endIndex; i++)
  {
    if (i == selectedIndex)
    {
      this->getGraphics()->setTextColor(BLACK, WHITE);
    } else
    {
      this->getGraphics()->setTextColor(WHITE, BLACK);
    }
    this->getGraphics()->setCursor(2, y);
    this->getGraphics()->print(L(items[i]->id));
    if (i == selectedIndex)
    {
      if (selectedItem->editable)
      {
        selectedItem->render();
      }
    }
    this->getGraphics()->println();
    y += 8;
  }
  this->getGraphics()->display();
}


MenuScreen::MenuScreen(Adafruit_SSD1306 *graphics) : Screen(graphics)
{
  this->selectedIndex = 0;
  this->endIndex = items.size();
  this->startIndex = 0;
}

void MenuScreen::addMenuItem(MenuItem *item)
{
  this->items.push_back(item);
}

void MenuScreen::onForward()
{
  MenuItem *selectedItem = this->items[this->selectedIndex];
  if (selectedItem->editable)
  {
    selectedItem->change(true);
  } else
  {
    this->selectedIndex++;
    if (this->selectedIndex > this->items.size() - 1)
    {
      this->selectedIndex = this->items.size() - 1;
    }
  }
}

void MenuScreen::onBackward()
{
  MenuItem *selectedItem = this->items[this->selectedIndex];
  if (selectedItem->editable)
  {
    selectedItem->change(false);
  } else
  {
    this->selectedIndex--;
    if (this->selectedIndex < 0)
    {
      this->selectedIndex = 0;
    }
  }
}
void MenuScreen::onClick()
{
  MenuItem *selectedItem = this->items[this->selectedIndex];
  if (selectedItem->click != nullptr)
  {
    selectedItem->click();
  }
}
