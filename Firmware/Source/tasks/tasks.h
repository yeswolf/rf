//
// Created by jetbrains on 12/23/20.
//

#ifndef RF_TASKS_H
#define RF_TASKS_H
#ifdef __cplusplus
extern "C" {
#endif
void StartupTask(void *args);
void BlinkTask(void *args);
void DisplayTask(void *args);
void ButtonTask(void *args);
void TransmitReceiveTask(void *args);
#ifdef __cplusplus
}
#endif



#endif //RF_TASKS_H
