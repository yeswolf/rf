//
// Created by jetbrains on 04.03.2020.
//

#ifndef MARI_FAKE_CONFIG_H
#define MARI_FAKE_CONFIG_H

#include <cstdint>
#include "stm32f1xx_hal.h"
#ifdef __cplusplus
extern "C" {
#endif
extern I2C_HandleTypeDef hi2c1;
extern I2C_HandleTypeDef hi2c2;
extern SPI_HandleTypeDef hspi3;
extern SPI_HandleTypeDef hspi1;
extern UART_HandleTypeDef huart2;
#include <drivers/common/hal_config.h>
#ifdef __cplusplus
}
#endif
#endif //MARI_FAKE_CONFIG_H
