//
// Created by jetbrains on 09.03.2020.
//

#include <stm32f1xx_hal.h>
#include "SystemDriver.h"

uint32_t SystemDriver::GetTick()
{
  return HAL_GetTick();
}

void SystemDriver::TickInc()
{
  HAL_IncTick();
}

uint32_t SystemDriver::GetUID0()
{
  return HAL_GetUIDw0();
}

uint32_t SystemDriver::GetUID1()
{
  return HAL_GetUIDw1();
}

uint32_t SystemDriver::GetUID2()
{
  return HAL_GetUIDw2();
}

void SystemDriver::Delay(uint32_t ms)
{
  HAL_Delay(ms);
}
