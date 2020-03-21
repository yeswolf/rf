//
// Created by jetbrains on 2019-08-01.
//

#ifndef DIGIRADIO_AUDIO_H
#define DIGIRADIO_AUDIO_H


#include "stm32f1xx_hal.h"
#include <drivers/ak4954aen/AK4954.h>
#include <drivers/SystemDriver.h>
#include <common/UI.h>
#ifdef __cplusplus
extern "C" {
#endif
extern SystemDriver sys;
void rtos();
void nortos();
#ifdef __cplusplus
}
#endif
#endif //DIGIRADIO_AUDIO_H
