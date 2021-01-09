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
PublishSubject<T>::PublishSubject(int elements, int minimalStacks):minimalStacks(minimalStacks), queueElements(elements)
{
  queue = xQueueCreate(elements, sizeof(T));
  int status;
  const char *name = abi::__cxa_demangle(typeid(T).name(), 0, 0, &status);
  size_t nameLength = strlen(name);
  taskName = std::string(name, name + nameLength) + "Task";
}

template<typename T>
void PublishSubject<T>::Start()
{
  LoggerRepository *logger = Loggers::main;

  PublishSubjectArgs<T> *args = new PublishSubjectArgs<UsbItem>(queue, this);
  logger->log("Created task name: " + taskName);
  xTaskCreate([](void *args) {
    LoggerRepository *logger = Loggers::main;
    PublishSubjectArgs<T> *publishSubjectArgs = static_cast<PublishSubjectArgs<T> *>(args);
    for (;;)
    {
      T item;
      if (xQueueReceive(publishSubjectArgs->queue, &item, portMAX_DELAY))
      {
        if (publishSubjectArgs->subject->OnReceive != nullptr)
        {
          publishSubjectArgs->subject->OnReceive(item);
        }
      }
    }
  }, taskName.c_str(), configMINIMAL_STACK_SIZE * minimalStacks, args, configMAX_PRIORITIES - 1, &task);
}

template<typename T>
void PublishSubject<T>::Stop()
{
  if (task != nullptr)
  {
    vTaskDelete(task);
  }
  if (queue != nullptr)
  {
    vQueueDelete(queue);
  }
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

template
class PublishSubjectArgs<UsbItem>;

template
class PublishSubject<UsbItem>;