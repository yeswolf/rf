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
  int status;
  const char *name = abi::__cxa_demangle(typeid(T).name(), 0, 0, &status);
  size_t nameLength = strlen(name);
  taskName = std::string(name, name + nameLength) + "Task";
}

template<typename T>
void PublishSubject<T>::Start()
{

}

template<typename T>
void PublishSubject<T>::Stop()
{

}

template<typename T>
void PublishSubject<T>::OnNext(T *item, bool fromISR)
{
  OnReceive(*item);
}

template
class PublishSubjectArgs<UsbItem>;

template
class PublishSubject<UsbItem>;