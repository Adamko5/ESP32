#include "SignalHistory.h"

void SignalHistory::record(uint32_t now, std::optional<int16_t> rssi) {
  expire(now);
  if (count == Capacity) discardOldest();
  samples[(first + count) % Capacity] = {now, rssi};
  ++count;
}

void SignalHistory::expire(uint32_t now) {
  while (count > 0 && now - samples[first].time > WindowMs) {
    discardOldest();
  }
}

void SignalHistory::clear() {
  first = 0;
  count = 0;
}

const SignalHistory::Sample& SignalHistory::sample(std::size_t index) const {
  if (count == 0 || index >= count) return samples[first];
  return samples[(first + index) % Capacity];
}

void SignalHistory::discardOldest() {
  first = (first + 1) % Capacity;
  --count;
}
