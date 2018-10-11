//
// Created by jetbrains on 20/07/2018.
//

#ifndef RADIO_EVENT_H
#define RADIO_EVENT_H


enum EventType {
    KEYBOARD,
    ENCODER
};

enum KeyEventType {
    KEYUP,
    KEYDOWN,
    NONE = -1
};

enum EncoderEventType {
    FORWARD,
    BACKWARD,
    IDLE = -1
};

class Event {
private:
    EventType type;
public:
    EventType getType() const;

    void setType(EventType type);

public:
    Event(EventType type);
};

class KeyBoardEvent: public Event {
private:
    KeyEventType keyEventType;
public:
    KeyEventType getKeyEventType() const;

    void setKeyEventType(KeyEventType keyEventType);

public:
    KeyBoardEvent(KeyEventType type);
};

class EncoderEvent: public Event {
private:
    EncoderEventType encoderEventType;
public:
    EncoderEventType getEncoderEventType() const;

    void setEncoderEventType(EncoderEventType encoderEventType);

public:
    EncoderEvent(EncoderEventType type);
};

#endif //RADIO_EVENT_H
