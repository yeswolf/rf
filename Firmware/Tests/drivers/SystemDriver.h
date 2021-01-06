//
// Created by jetbrains on 09.03.2020.
//

#ifndef RF_SYSTEMDRIVER_H
#define RF_SYSTEMDRIVER_H

#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif
class SystemDriver {
public:
  void TickInc();

  uint32_t GetTick();

  uint32_t tick;

  static uint32_t GetUID0();

  static uint32_t GetUID1();

  static uint32_t GetUID2();

  void Delay(uint32_t ms);
};
#ifdef __cplusplus
}
#endif
#endif //RF_SYSTEMDRIVER_H
