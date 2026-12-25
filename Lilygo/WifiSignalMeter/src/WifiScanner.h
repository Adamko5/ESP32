#pragma once

#include <cstdint>
#include <optional>

struct AccessPoint {
  char name[33];
  uint8_t bssid[6];
  int16_t rssi;
  uint8_t channel;
};

struct SignalReading {
  int16_t rssi;
  uint8_t channel;
};

class WifiScanner {
 public:
  void begin();
  void start(uint8_t channel);
  // Returns true once per finished scan. Read the results before releasing them.
  bool poll();
  bool busy() const { return scanPending; }
  bool failed() const { return resultCount < 0; }
  bool coversAllChannels() const { return scanChannel == 0; }
  int readAccessPoints(AccessPoint* networks, int capacity) const;
  std::optional<SignalReading> readSignal(const uint8_t (&targetBssid)[6]) const;
  void releaseResults();

 private:
  bool scanPending = false;
  uint8_t scanChannel = 0;
  int16_t resultCount = 0;
};
