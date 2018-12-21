#include <spi.h>
#include "nrf24_hal.h"
uint8_t nRF24_LL_RW(uint8_t data) {
	// Wait until TX buffer is empty
	uint8_t result;
	if(HAL_SPI_TransmitReceive(&hspi3,&data,&result,1,2000)!=HAL_OK) {
		Error_Handler();
	};
	return result;
}
