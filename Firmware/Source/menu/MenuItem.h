#ifndef RADIO_MENUITEM_H
#define RADIO_MENUITEM_H


#include <cstdint>
#include <functional>
#include <settings/data/Settings.h>
class MenuItem {
public:
    MenuItem(uint8_t id);

public:
  uint8_t id;
  bool editable;
  std::function<void()> click;
  std::function<void(bool)> change;
  std::function<void()> render;
  std::function<void()> saved;
  void toggle();
};


#endif //RADIO_MENUITEM_H
