//
// Created by jetbrains on 05.03.2020.
//

#ifndef MARI_BITUTILS_H
#define MARI_BITUTILS_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

bool bitg(uint8_t value, uint8_t mask);

void bits(uint8_t* value, uint8_t mask, uint8_t on);


#ifdef __cplusplus
}
#endif
#endif //MARI_BITUTILS_H
