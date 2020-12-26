//
// Created by jetbrains on 12/26/20.
//

#include <SEGGER_RTT.h>
#include <logging/LoggerRepository.h>
#include <logging/Loggers.h>
#include <cstring>
#include "PublishSubject.h"
#include "USBSource.h"
#include <cxxabi.h>

template<typename T>
PublishSubject<T>::PublishSubject(int elements, int minimalStacks)
{
  LoggerRepository* logger = Loggers::main;

  queue = xQueueCreate(elements, sizeof(T));

  PublishSubjectArgs<T>* args  = new PublishSubjectArgs<UsbItem>(queue, this);

  int     status;
  const char *name = abi::__cxa_demangle(typeid(T).name(), 0, 0, &status);
  size_t nameLength = strlen(name);
  std::string taskName = std::string (name, name+nameLength) + "Task";

  logger->log("Created task name: " + taskName);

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
  }, taskName.c_str(), configMINIMAL_STACK_SIZE * minimalStacks, args, configMAX_PRIORITIES - 1, nullptr);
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