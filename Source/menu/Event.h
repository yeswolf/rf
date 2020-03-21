#ifndef RADIO_EVENT_H
#define RADIO_EVENT_H
enum EventType {
  KEYBOARD,
  ENCODER,
  SERIAL
};
enum KeyEventType {
  CLICK,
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
  KeyEventType key;
  EncoderEventType direction;
public:
  KeyEventType getKey() const;

  void setKey(KeyEventType key);

  EncoderEventType getDirection() const;

  void setDirection(EncoderEventType direction);

  Event(EventType type);

  EventType getType() const;

  void setType(EventType type);
};

#endif //RADIO_EVENT_H
