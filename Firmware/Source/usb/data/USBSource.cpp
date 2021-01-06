//
// Created by jetbrains on 12/26/20.
//

#include <logging/LoggerRepository.h>
#include <logging/Loggers.h>
#include <usbd_cdc_if.h>

#include "USBSource.h"
#include "PublishSubject.h"
void USBSource::StartListen()
{
  this->Updates->Start();
}

void USBSource::StopListen()
{
  this->Updates->Stop();
}

uint8_t USBSource::Write(uint8_t *data, uint32_t length)
{
  return CDC_Transmit_FS(data, length);
}

USBSource::USBSource()
{
  Updates = new PublishSubject<UsbItem>(5, 3);
}