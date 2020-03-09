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
