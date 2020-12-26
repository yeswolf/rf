//
// Created by jetbrains on 12/26/20.
//

#include <logging/LoggerRepository.h>
#include <logging/Loggers.h>
#include "USBSource.h"
#include "PublishSubject.h"
void USBSource::StartListen()
{
  Updates = new PublishSubject<UsbItem>(5, 2);
}

void USBSource::StopListen()
{

}

void USBSource::Write(UsbItem *item)
{

}