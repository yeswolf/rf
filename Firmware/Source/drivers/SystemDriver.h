//
// Created by jetbrains on 09.03.2020.
//

#ifndef RF_SYSTEMDRIVER_H
#define RF_SYSTEMDRIVER_H

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif
class SystemDriver {
public:
  void TickInc();

  uint32_t GetTick();

  static uint32_t GetUID0();

  static uint32_t GetUID1();

  static uint32_t GetUID2();
};
#ifdef __cplusplus
}
#endif
#endif //RF_SYSTEMDRIVER_H
