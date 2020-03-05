//
// Created by jetbrains on 05.03.2020.
//
#include "BitUtils.h"

bool bitg(uint8_t value, uint8_t mask)
{
  return value & mask;
}

void bits(uint8_t* value, uint8_t mask, uint8_t on)
{
  *value ^= (-on ^ (*value)) & mask;
}

