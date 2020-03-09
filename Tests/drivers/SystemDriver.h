//
// Created by jetbrains on 09.03.2020.
//

#ifndef MARI_SYSTEMDRIVER_H
#define MARI_SYSTEMDRIVER_H

#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif
class SystemDriver {
public:
  void TickInc();

  uint32_t GetTick();

  uint32_t tick;
};
#ifdef __cplusplus
}
#endif
#endif //MARI_SYSTEMDRIVER_H
