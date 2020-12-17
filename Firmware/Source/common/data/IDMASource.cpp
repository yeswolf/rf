//
// Created by jetbrains on 2019-06-13.
//

#include "IDMASource.h"

void IDMASource::Wait()
{
  if (this->dma) {
    while (!finished) {}
  }
}

void IDMASource::Start()
{
  finished = false;
}

void IDMASource::Finish()
{
  finished = true;
}

bool IDMASource::isDma() const
{
  return dma;
}

void IDMASource::setDma(bool dma)
{
  this->dma = dma;
}

bool IDMASource::isFinished() const
{
  return finished;
}

void IDMASource::setFinished(bool finished)
{
  IDMASource::finished = finished;
}

IDMASource::IDMASource(bool dma) : dma(dma)
{}
