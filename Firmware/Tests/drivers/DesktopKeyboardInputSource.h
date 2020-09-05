//
// Created by jetbrains on 09.03.2020.
//

#ifndef RF_DESKTOPKEYBOARDINPUTSOURCE_H
#define RF_DESKTOPKEYBOARDINPUTSOURCE_H

#include <menu/sources/InputSource.h>
#include <SDL_scancode.h>
#include <SDL_events.h>

class DesktopKeyboardInputSource: public InputSource {
public:
  SDL_Event lastEvent;
  DesktopKeyboardInputSource();

  void event(Event *event) override;

  EventType acceptableType() override;

private:
  EncoderEventType eventType;
};

#endif //RF_DESKTOPKEYBOARDINPUTSOURCE_H
