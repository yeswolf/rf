//
// Created by jetbrains on 12/26/20.
//

#ifndef RF_USBSOURCE_H
#define RF_USBSOURCE_H

#include <common/Globals_C.h>
#include <functional>
#include "PublishSubject.h"

class USBSource {
public:
  PublishSubject<UsbItem> *Updates;

  USBSource();

  void StartListen();

  void StopListen();

  uint8_t Write(uint8_t *data, uint32_t length);
};

#endif //RF_USBSOURCE_H
