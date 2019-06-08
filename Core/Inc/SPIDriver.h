/*
 * SPIDriver.h
 *
 *  Created on: 25 мая 2019 г.
 *      Author: dswol
 */

#ifndef SRC_SPIDRIVER_H_
#define SRC_SPIDRIVER_H_
#include "stm32f1xx_hal.h"
#include <stdio.h>
#include <FreeRTOS.h>
#include <string.h>
#include <semphr.h>
#include <queue.h>

class SPIDriver {
public:
	SPI_HandleTypeDef* spi;

	virtual ~SPIDriver();
	SPIDriver(SPI_HandleTypeDef* spi);
	SPIDriver();

	SemaphoreHandle_t xSema;


	uint8_t receive(uint8_t* buf, size_t n);
	void send(const uint8_t* buf, size_t n);
	uint8_t send_recv(uint8_t* tx, uint8_t* rx, size_t n);
	void dmaComplete();

};

#endif /* SRC_SPIDRIVER_H_ */
