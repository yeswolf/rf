//
// Created by jetbrains on 2019-06-13.
//

#ifndef DIGIRADIO_ISIGNAL_H
#define DIGIRADIO_ISIGNAL_H
#ifdef __cplusplus
extern "C" {
#endif
class Signal
{
private:
    bool finished;
public:
    void Start();
    void Wait();
    void Finish();
    bool dma;
};
#ifdef __cplusplus
}
#endif
#endif //DIGIRADIO_ISIGNAL_H
