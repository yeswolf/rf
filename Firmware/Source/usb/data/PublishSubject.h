//
// Created by jetbrains on 12/26/20.
//

#ifndef RF_PUBLISHSUBJECT_H
#define RF_PUBLISHSUBJECT_H

#include <FreeRTOS.h>
#include <queue.h>
#include <functional>



template<typename T>
class PublishSubject {
public:
  PublishSubject(int queueElements, int minimalStacks);

  void OnNext(T* item, bool fromISR = false);

  std::function<void(T)> OnReceive;

  QueueHandle_t queue;
};

template<typename T>
class PublishSubjectArgs {
public:
  PublishSubjectArgs(QueueHandle_t queue, PublishSubject<T> *subject) : queue(queue), subject(subject)
  {}

  PublishSubject <T>* subject;
  QueueHandle_t queue;
};


#endif //RF_PUBLISHSUBJECT_H
