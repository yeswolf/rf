
//
// Created by jetbrains on 20/07/2018.
//

#include "menu/sources/EncoderInputSource.h"

EncoderInputSource::EncoderInputSource(TIM_TypeDef *tim) {
    this->tim = tim;
}

EventType EncoderInputSource::acceptableType() {
    return ENCODER;
}

void EncoderInputSource::event(Event *event)
{
  const EncoderEventType direction = (!(this->tim->CR1 & TIM_CR1_DIR)) ? FORWARD : BACKWARD;
  event->setType(ENCODER);
  event->setDirection(direction);
}
