//
// Created by jetbrains on 2019-06-13.
//

#include "drivers/ISignal.h"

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

uint32_t Signal::Finish()
{
  finished = true;
}
