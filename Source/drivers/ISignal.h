//
// Created by jetbrains on 2019-06-13.
//

#ifndef DIGIRADIO_ISIGNAL_H
#define DIGIRADIO_ISIGNAL_H

#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif
class Signal
{
public:
    void Start();
    void Wait();
    virtual void Finish();
    bool dma;
    bool finished;
};
#ifdef __cplusplus
}
#endif
#endif //DIGIRADIO_ISIGNAL_H
