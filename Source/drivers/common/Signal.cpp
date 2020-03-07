//
// Created by jetbrains on 2019-06-13.
//

#include "Signal.h"

void Signal::Wait()
{
  if (this->dma) {
    while (!finished) {}
  }
}

void Signal::Start()
{
  finished = false;
}

void Signal::Finish()
{
  finished = true;
}

bool Signal::isDma() const
{
  return dma;
}

void Signal::setDma(bool dma)
{
  Signal::dma = dma;
}

bool Signal::isFinished() const
{
  return finished;
}

void Signal::setFinished(bool finished)
{
  Signal::finished = finished;
}
