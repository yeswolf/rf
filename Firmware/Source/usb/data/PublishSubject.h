//
// Created by jetbrains on 12/26/20.
//

#ifndef RF_PUBLISHSUBJECT_H
#define RF_PUBLISHSUBJECT_H

#include <FreeRTOS.h>
#include <queue.h>
#include <task.h>
#include <functional>

template<typename T>
class PublishSubject {
private:
  QueueHandle_t queue;
  int queueElements;
  TaskHandle_t task;
  int minimalStacks;
  std::string taskName;
public:
  PublishSubject(int queueElements, int minimalStacks);

  void Start();

  void Stop();

  void OnNext(T *item, bool fromISR = false);

  std::function<void(T)> OnReceive;
};

template<typename T>
class PublishSubjectArgs {
public:
  PublishSubjectArgs(QueueHandle_t queue, PublishSubject<T> *subject) : queue(queue), subject(subject)
  {}

  PublishSubject<T> *subject;
  QueueHandle_t queue;
};

#endif //RF_PUBLISHSUBJECT_H
