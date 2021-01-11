//
// Created by jetbrains on 12/23/20.
//

#include "callbacks.h"



void HAL_I2C_MemTxCpltCallback(I2C_HandleTypeDef *hi2c) {
  if (hi2c->Instance == I2C1) {
    codec.Finish();
    flashSource->Finish();
  }
}

void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef *hi2c) {
  if (hi2c->Instance == I2C1) {
    codec.Finish();
    flashSource->Finish();
  }
}

void HAL_I2S_RxCpltCallback(I2S_HandleTypeDef *hi2s) {
  diags.gotAudio++;
  AudioItem newItem{};
  for (uint32_t i = BUFFER_LENGTH; i < BUFFER_LENGTH * 2; ++i) {
    newItem.packet[i - BUFFER_LENGTH] = audioBuffer[i * 2];
  }
  xQueueSendFromISR(audioQueue, &newItem, NULL);
}

void HAL_I2S_RxHalfCpltCallback(I2S_HandleTypeDef *hi2s) {
  diags.gotAudio++;
  AudioItem newItem{};
  for (uint32_t i = 0; i < BUFFER_LENGTH; ++i) {
    newItem.packet[i] = audioBuffer[i * 2];
  }
  xQueueSendFromISR(audioQueue, &newItem, NULL);
}

void HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s) {
  diags.gotAudio++;
  AudioItem item{};
  if (xQueueReceiveFromISR(audioQueue, &item, NULL) == pdTRUE) {
    for (uint32_t i = BUFFER_LENGTH; i < BUFFER_LENGTH * 2; ++i) {
      audioBuffer[i * 2] = item.packet[i - BUFFER_LENGTH];
      audioBuffer[i * 2 + 1] = item.packet[i - BUFFER_LENGTH];
    }
  }
}

void HAL_I2S_TxHalfCpltCallback(I2S_HandleTypeDef *hi2s) {
  diags.gotAudio++;
  AudioItem item{};
  if (xQueueReceiveFromISR(audioQueue, &item, NULL) == pdTRUE) {
    for (uint32_t i = 0; i < BUFFER_LENGTH; ++i) {
      audioBuffer[i * 2] = item.packet[i];
      audioBuffer[i * 2 + 1] = item.packet[i];
    }
  }
}

void HAL_I2S_ErrorCallback(I2S_HandleTypeDef *hi2s) {

}

void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi) {
  if (hspi->Instance == SPI1) {
    rf.getSpi()->Finish();
  } else {
    display.Finish();
  }
}

void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi) {
  if (hspi->Instance == SPI1) {
    rf.getSpi()->Finish();
  } else {
    display.Finish();
  }
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi) {
  if (hspi->Instance == SPI1) {
    rf.getSpi()->Finish();
  } else {
    display.Finish();
  }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
  rf.Finish();
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim) {
  if (htim->Instance == TIM1) {
    uint8_t dummy = 0;
    xQueueSendFromISR(encoderQueue, &dummy, NULL);
  }
}

/**
 * @brief  Period elapsed callback in non blocking mode
 * @note   This function is called  when TIM7 interrupt took place, inside
 * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
 * a global variable "uwTick" used as application time base.
 * @param  htim : TIM handle
 * @retval None
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM7) {
    sys.TickInc();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}
