#include "SignalHistory.h"

void SignalHistory::record(uint32_t now, std::optional<int16_t> rssi) {
  expire(now);
  if (count == Capacity) discardOldest();
  samples[(first + count) % Capacity] = {now, rssi};
  ++count;
}

void SignalHistory::expire(uint32_t now) {
  // Unsigned elapsed time still works when the ESP32 millisecond counter wraps.
  while (count > 0 && now - samples[first].time > WindowMs) {
    discardOldest();
  }
}

void SignalHistory::clear() {
  first = 0;
  count = 0;
}

const SignalHistory::Sample& SignalHistory::sample(std::size_t index) const {
  return samples[(first + index) % Capacity];
}

void SignalHistory::discardOldest() {
  first = (first + 1) % Capacity;
  --count;
}
