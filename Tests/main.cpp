#define CATCH_CONFIG_MAIN  // This tells Catch to provide a main() - only do this in one cpp file

#include "catch.hpp"
#include <BitUtils.h>
#include <AK4954.h>
#include <AK4954reg.h>

I2C_HandleTypeDef hi2c1;
SPI_HandleTypeDef hspi3;
SPI_HandleTypeDef hspi1;

