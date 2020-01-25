//
// Created by jetbrains on 20/07/2018.
//

#ifndef RADIO_ENCODERINPUTSOURCE_H
#define RADIO_ENCODERINPUTSOURCE_H


#include "InputSource.h"
#include "stm32f1xx_hal.h"

class EncoderInputSource: public InputSource {
public:
    Event *getEvent() override;
    EncoderInputSource(TIM_TypeDef * tim);

    EventType acceptableType() override;

private:
    TIM_TypeDef *tim;
    EncoderEventType eventType;
};


#endif //RADIO_ENCODERINPUTSOURCE_H
