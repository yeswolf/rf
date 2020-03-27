#define CATCH_CONFIG_MAIN  // This tells Catch to provide a main() - only do this in one cpp file

#include <drivers/common/fake_config.h>
#include <drivers/SystemDriver.h>
#include "catch.hpp"

I2C_HandleTypeDef hi2c1;
SPI_HandleTypeDef hspi3;
SPI_HandleTypeDef hspi1;
UART_HandleTypeDef huart2;
