//
// Created by jetbrains on 2019-06-13.
//

#ifndef DIGIRADIO_ISIGNAL_H
#define DIGIRADIO_ISIGNAL_H

#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif
class IDMASource {
private:
  bool dma;
  bool finished;
public:
  IDMASource(bool dma);

  bool isDma() const;

  virtual void setDma(bool dma);

  bool isFinished() const;

  void setFinished(bool finished);

  void Start();

  void Wait();

  void Finish();
};
#ifdef __cplusplus
}
#endif
#endif //DIGIRADIO_ISIGNAL_H
