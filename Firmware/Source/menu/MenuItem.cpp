//
// Created by jetbrains on 20/07/2018.
//

#include <common/Globals.h>
#include "menu/MenuItem.h"

MenuItem::MenuItem(uint8_t id) : id(id) {
  this->editable = false;
  this->saved = [](void)->void {
  };
}

void MenuItem::toggle()
{
  this->editable = !this->editable;
  if (!this->editable)
  {
    saved();
    settingsRepository->SaveSettings(settings);
  }
}
