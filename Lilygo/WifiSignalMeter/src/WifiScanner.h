#pragma once

#include <cstdint>
#include <optional>

struct AccessPoint {
  char name[33];
  uint8_t bssid[6];
  int16_t rssi;
};

class WifiScanner {
 public:
  void begin();
  void start();
  // Returns true once per finished scan. Read the results before releasing them.
  bool poll();
  bool busy() const { return scanPending; }
  bool failed() const { return resultCount < 0; }
  int readAccessPoints(AccessPoint* networks, int capacity) const;
  std::optional<int16_t> readRssi(const uint8_t (&targetBssid)[6]) const;
  void releaseResults();

 private:
  bool scanPending = false;
  int16_t resultCount = 0;
};
