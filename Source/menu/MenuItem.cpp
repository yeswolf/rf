//
// Created by jetbrains on 20/07/2018.
//

#include "menu/MenuItem.h"

MenuItem::MenuItem(uint8_t id) : id(id) {
  this->editable = false;
}

void MenuItem::toggle()
{
  this->editable = !this->editable;
}
