#include "catch.hpp"
#include <drivers/a7190/A7190.h>
#include <common/Globals.h>

TEST_CASE("RF")
{
  SECTION("Init")
  {
    rf.InitPeripherals(&hspi1, SPI1_SS_GPIO_Port, SPI1_SS_Pin);
    rf.setDma(false);
    rf.Init();
    bool ok = rf.SelfCheck();
  }
}

