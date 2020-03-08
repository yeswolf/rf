#include "catch.hpp"
#include <drivers/a7190/A7190.h>

A7190 rf;

TEST_CASE("RF")
{
  rf.setDma(false);
  SECTION("Init")
  {
    rf.InitPeripherals(&hspi1, SPI1_SS_GPIO_Port, SPI1_SS_Pin);
    rf.Init();
    bool ok = rf.SelfCheck();
  }
}

