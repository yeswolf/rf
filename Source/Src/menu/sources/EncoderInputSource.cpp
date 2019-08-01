//
// Created by jetbrains on 20/07/2018.
//

#include "menu/sources/EncoderInputSource.h"

Event *EncoderInputSource::getEvent() {
    const EncoderEventType newEvent = (!(this->tim->CR1 & TIM_CR1_DIR)) ? FORWARD : BACKWARD;
    this->eventType = newEvent;
    return new EncoderEvent(eventType);
}

EncoderInputSource::EncoderInputSource(TIM_TypeDef *tim) {
    this->tim = tim;
    this->eventType = IDLE;
}

EventType EncoderInputSource::acceptableType() {
    return ENCODER;
}
