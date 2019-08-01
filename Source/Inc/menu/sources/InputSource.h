//
// Created by jetbrains on 20/07/2018.
//

#ifndef RADIO_INPUTSOURCE_H
#define RADIO_INPUTSOURCE_H


#include <menu/Event.h>

class InputSource {
public:
    virtual EventType acceptableType() = 0;
    virtual Event* getEvent() = 0;
};



#endif //RADIO_INPUTSOURCE_H
