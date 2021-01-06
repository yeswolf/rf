//
// Created by jetbrains on 09.03.2020.
//

#include <stm32f1xx_hal.h>
#include "SystemDriver.h"

uint32_t SystemDriver::GetTick()
{
  return tick;
}

void SystemDriver::TickInc()
{
  tick++;
}

uint32_t SystemDriver::GetUID0()
{
  return 1;
}

uint32_t SystemDriver::GetUID1()
{
  return 2;
}

uint32_t SystemDriver::GetUID2()
{
  return 3;
}

void SystemDriver::Delay(uint32_t ms)
{

}
