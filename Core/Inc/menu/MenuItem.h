//
// Created by jetbrains on 20/07/2018.
//

#ifndef RADIO_MENUITEM_H
#define RADIO_MENUITEM_H


#include <cstdint>
class MenuItem {
public:
    MenuItem(const char *title, uint16_t id);

public:
    char* title;
    uint16_t id;
};


#endif //RADIO_MENUITEM_H
