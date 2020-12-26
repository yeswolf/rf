//
// Created by jetbrains on 12/26/20.
//

#include <SEGGER_RTT.h>
#include <logging/LoggerRepository.h>
#include <logging/Loggers.h>
#include "PublishSubject.h"
#include "USBSource.h"

template<typename T>
PublishSubject<T>::PublishSubject(int elements, int minimalStacks)
{
  queue = xQueueCreate(elements, sizeof(T));
  PublishSubjectArgs<T>* args  = new PublishSubjectArgs<UsbItem>(queue, this);

  xTaskCreate([](void *args) {
    LoggerRepository* logger = Loggers::main;

    PublishSubjectArgs<T>* publishSubjectArgs = static_cast<PublishSubjectArgs<T>*>(args);
    for(;;){
      T item;
      if (xQueueReceive(publishSubjectArgs->queue, &item, 0)){
        if(publishSubjectArgs->subject->OnReceive != nullptr){
          publishSubjectArgs->subject->OnReceive(item);
        }
      }
    }
  }, "UsbTask", configMINIMAL_STACK_SIZE * minimalStacks, args, configMAX_PRIORITIES - 1, nullptr);
}

template<typename T>
void PublishSubject<T>::OnNext(T *item, bool fromISR)
{
  if (fromISR)
  {
    xQueueSendFromISR(this->queue, item, 0);
  } else
  {
    xQueueSend(this->queue, item, 0);
  }
}
template class PublishSubjectArgs<UsbItem>;
template class PublishSubject<UsbItem>;