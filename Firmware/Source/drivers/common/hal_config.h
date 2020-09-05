//
// Created by jetbrains on 01.02.2020.
//

#ifndef MARI_HAL_CONFIG_H
#define MARI_HAL_CONFIG_H
#ifdef __cplusplus
extern "C" {
#endif
#define DISPLAY_SPI             hspi3
#define DISPLAY_CS_PORT         GPIOC
#define DISPLAY_CS_PIN          GPIO_PIN_7
#define DISPLAY_RESET_PORT      GPIOB
#define DISPLAY_RESET_PIN       GPIO_PIN_8
#define DISPLAY_DC_PORT         GPIOB
#define DISPLAY_DC_PIN          GPIO_PIN_9

#define RF_SPI                  hspi1

#define MAIN_I2C                hi2c1
#define DEVICES_I2C             hi2c2
#define DEVICES_I2C_DEFAULT_ADDR  7 << 1

#define AK4954_I2C_ADDR         0x24
#define FLASH_ADDR              0xA0
#ifdef __cplusplus
}
#endif
#endif //MARI_HAL_CONFIG_H
