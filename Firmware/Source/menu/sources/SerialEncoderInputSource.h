//
// Created by jetbrains on 01.02.2020.
//

#ifndef MARI_SERIALENCODERINPUTSOURCE_H
#define MARI_SERIALENCODERINPUTSOURCE_H

#include <string>
#include "InputSource.h"

class SerialEncoderInputSource : public InputSource {
private:
  std::string command;
public:
  const std::string &getCommand() const;

  void setCommand(const std::string &command);

public:


  EventType acceptableType() override;

  void event(Event *event) override;
};

#endif //MARI_SERIALENCODERINPUTSOURCE_H
