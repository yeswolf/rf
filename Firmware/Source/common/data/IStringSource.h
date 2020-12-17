//
// Created by jetbrains on 11/19/20.
//

#ifndef RF_ISTRINGSOURCE_H
#define RF_ISTRINGSOURCE_H
#include <string>

#include "IByteSource.h"
using namespace std;

class IStringSource: protected IByteSource {
public:
  IStringSource(bool dma);
public:
  virtual void Write(std::string message) = 0;
};

#endif //RF_ISTRINGSOURCE_H
