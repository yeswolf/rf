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

  PublishSubject<UsbItem>* Updates;
  void StartListen();
  void StopListen();
  void Write(UsbItem *item);

};

#endif //RF_USBSOURCE_H
