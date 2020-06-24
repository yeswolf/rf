//
// Created by jetbrains on 20/07/2018.
//

#include "menu/Event.h"

Event::Event(EventType type)
{
  this->type = type;
  this->key = NONE;
}

EventType Event::getType() const
{
  return type;
}

void Event::setType(EventType type)
{
  Event::type = type;
}

KeyEventType Event::getKey() const
{
  return key;
}

void Event::setKey(KeyEventType key)
{
  Event::key = key;
}

EncoderEventType Event::getDirection() const
{
  return direction;
}

void Event::setDirection(EncoderEventType direction)
{
  Event::direction = direction;
}
