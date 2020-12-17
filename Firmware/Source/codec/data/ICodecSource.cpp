//
// Created by jetbrains on 11/19/20.
//

#include "ICodecSource.h"

ICodecSource::ICodecSource(I2C_HandleTypeDef *hi2C, uint16_t address, bool dma) : I2CSource(hi2C, address, dma)
{}
