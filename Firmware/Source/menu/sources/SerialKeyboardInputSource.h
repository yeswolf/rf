//
// Created by jetbrains on 01.02.2020.
//

#ifndef RF_SERIALKEYBOARDINPUTSOURCE_H
#define RF_SERIALKEYBOARDINPUTSOURCE_H

#include <string>
#include "InputSource.h"

class SerialKeyboardInputSource: public InputSource {
private:
  std::string command;
public:
  const std::string &getCommand() const;

  void setCommand(const std::string &command);

public:
  EventType acceptableType() override;

  void event(Event *event) override;
};

#endif //RF_SERIALKEYBOARDINPUTSOURCE_H
