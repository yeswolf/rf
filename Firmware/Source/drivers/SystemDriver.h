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
};
#ifdef __cplusplus
}
#endif
#endif //RF_SYSTEMDRIVER_H
