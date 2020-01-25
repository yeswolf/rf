//
// Created by jetbrains on 20/07/2018.
//

#include "menu/Event.h"

Event::Event(EventType type) {
    this->type = type;
}

EventType Event::getType() const {
    return type;
}

void Event::setType(EventType type) {
    Event::type = type;
}

KeyBoardEvent::KeyBoardEvent(KeyEventType type) : Event(EventType::KEYBOARD) {
    this->keyEventType = type;
}

KeyEventType KeyBoardEvent::getKeyEventType() const {
    return keyEventType;
}

void KeyBoardEvent::setKeyEventType(KeyEventType keyEventType) {
    KeyBoardEvent::keyEventType = keyEventType;
}

EncoderEvent::EncoderEvent(EncoderEventType type) : Event(EventType::ENCODER) {
    this->encoderEventType = type;
}

EncoderEventType EncoderEvent::getEncoderEventType() const {
    return encoderEventType;
}

void EncoderEvent::setEncoderEventType(EncoderEventType encoderEventType) {
    EncoderEvent::encoderEventType = encoderEventType;
}
