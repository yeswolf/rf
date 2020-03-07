//
// Created by jetbrains on 2019-06-13.
//

#include "ISignal.h"

void ISignal::Wait()
{
  if (this->dma) {
    while (!finished) {}
  }
}

void ISignal::Start()
{
  finished = false;
}

void ISignal::Finish()
{
  finished = true;
}

bool ISignal::isDma() const
{
  return dma;
}

void ISignal::setDma(bool dma)
{
  ISignal::dma = dma;
}

bool ISignal::isFinished() const
{
  return finished;
}

void ISignal::setFinished(bool finished)
{
  ISignal::finished = finished;
}
