/*
 * SPIDriver.cpp
 *
 *  Created on: 25 мая 2019 г.
 *      Author: dswol
 */

#include "SPIDriver.h"
#include <stdio.h>
#include <string.h>
#include <stdio.h>

#include <queue.h>

SPIDriver::~SPIDriver() {
	// TODO Auto-generated destructor stub
}
SPIDriver::SPIDriver() {

	this->xSema= xSemaphoreCreateCounting(100, 0);

}

SPIDriver::SPIDriver(SPI_HandleTypeDef* spi) {
	// TODO Auto-generated constructor stub
	this->spi = spi;
	this->xSema= xSemaphoreCreateCounting(100, 0);
}
void SPIDriver::dmaComplete(){
	xSemaphoreGiveFromISR(xSema, NULL);
}

uint8_t SPIDriver::receive(uint8_t* buf, size_t n){
	// Start data transfer
    	memset(buf, 0xff, n);
    	HAL_StatusTypeDef result = HAL_SPI_TransmitReceive_DMA(this->spi, buf, buf, n);

    	// Wait until transfer is completed
    	xSemaphoreTake(xSema, 100);

    	return 0; // Ok status
}

void SPIDriver::send(const uint8_t* buf, size_t n){
	// Start data transfer
	HAL_StatusTypeDef result =	HAL_SPI_Transmit_DMA(this->spi, (uint8_t*)buf, n);

	    	// Wait until transfer is completed
	xSemaphoreTake(xSema, 100);
}

uint8_t SPIDriver:: send_recv(uint8_t* tx, uint8_t* rx, size_t n){
	HAL_StatusTypeDef result = HAL_SPI_TransmitReceive_DMA(this->spi, (uint8_t*)tx, (uint8_t*)rx, n);
	xSemaphoreTake(xSema, 100);

}
