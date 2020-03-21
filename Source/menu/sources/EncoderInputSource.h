//
// Created by jetbrains on 20/07/2018.
//

#ifndef RADIO_ENCODERINPUTSOURCE_H
#define RADIO_ENCODERINPUTSOURCE_H


#include "InputSource.h"
#include "stm32f1xx_hal.h"

class EncoderInputSource: public InputSource {
public:
    EncoderInputSource(TIM_TypeDef * tim);

    EventType acceptableType() override;

  void event(Event *event) override;

private:
    TIM_TypeDef *tim;
};


#endif //RADIO_ENCODERINPUTSOURCE_H
