//
// Created by jetbrains on 20/07/2018.
//

#include <common/Localization.h>
#include "menu/screens/base/MenuScreen.h"


void MenuScreen::render() {

//  this->getGraphics()->clearDisplay();
    this->getGraphics()->setCursor(0, 0);
    const int scale = 1;
    this->getGraphics()->setTextSize(scale);
    this->getGraphics()->setTextColor(WHITE);

    int height = 8 * scale;
    for (int i = 0; i < items.size(); i++) {
        if (i == selectedIndex) {
            this->getGraphics()->setTextColor(BLACK, WHITE);
        } else {
            this->getGraphics()->setTextColor(WHITE, BLACK);
        }
        this->getGraphics()->println(L(items[i]->id));
    }
    this->getGraphics()->display();
}


MenuScreen::MenuScreen(Adafruit_SSD1306 *graphics) : Screen(graphics) {
    this->selectedIndex = 0;
}

void MenuScreen::addMenuItem(MenuItem *item) {
    this->items.push_back(item);
}

void MenuScreen::onForward() {
    this->selectedIndex++;
    if (this->selectedIndex > this->items.size() - 1) {
        this->selectedIndex = this->items.size() - 1;
    }
}

void MenuScreen::onBackward() {
    this->selectedIndex--;
    if (this->selectedIndex < 0) {
        this->selectedIndex = 0;
    }
}

