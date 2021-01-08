//
// Created by jetbrains on 15.06.2020.
//

#ifndef RF_DIAGS_H
#define RF_DIAGS_H

class Diags {
public:
  uint32_t transferred = 0;
  uint32_t start = 0;
  uint32_t seconds = 0;
  uint32_t packetsPerSecond = 0;
  uint32_t bytesPerSecond = 0;
  uint32_t bitsPerSecond = 0;
  uint32_t rssi = 0;
  uint32_t mbps = 0;
  uint32_t packetLength = 0;
  uint32_t audioPackets = 0;
  uint32_t gotAudio = 0;
  uint32_t indicator = 0;
public:
  uint32_t getPacketLength() const
  {
    return packetLength;
  }

  void setPacketLength(uint32_t packetLength)
  {
    Diags::packetLength = packetLength;
  }

  uint32_t getRssi() const
  {
    return rssi;
  }

  void setRssi(uint32_t rssi)
  {
    Diags::rssi = rssi;
  }
  uint32_t getPacketsPerSecond() const
  {
    return packetsPerSecond;
  }

  void setPacketsPerSecond(uint32_t packetsPerSecond)
  {
    Diags::packetsPerSecond = packetsPerSecond;
  }

  uint32_t getBitsPerSecond() const
  {
    return bitsPerSecond;
  }

  void setBitsPerSecond(uint32_t bitsPerSecond)
  {
    Diags::bitsPerSecond = bitsPerSecond;
  }

  uint32_t getStart() const
  {
    return start;
  }

  void setStart(uint32_t start)
  {
    Diags::start = start;
  }

  uint32_t getTransferred() const
  {
    return transferred;
  }

  void setTransferred(uint32_t transferred)
  {
    Diags::transferred = transferred;
  }

  void incTransferred()
  {
    this->transferred++;
  }

  void Update(uint32_t ticks)
  {
    uint32_t msec = HAL_GetTick() - start;
    seconds = msec / 1000;
    packetsPerSecond = transferred / seconds;
    bytesPerSecond = packetLength * sizeof(uint32_t) * packetsPerSecond;
    bitsPerSecond = 8 * bytesPerSecond;
    mbps = bitsPerSecond / 1024 / 1024;
    audioPackets = gotAudio / seconds;
    indicator = !indicator;
  }
};

#endif //RF_DIAGS_H
