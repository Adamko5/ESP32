#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

class SignalHistory {
 public:
  static constexpr uint32_t SampleIntervalMs = 5000;
  static constexpr uint32_t WindowMs = 5 * 60 * 1000;

  struct Sample {
    uint32_t time;
    std::optional<int16_t> rssi;
  };

  void record(uint32_t now, std::optional<int16_t> rssi);
  void expire(uint32_t now);
  void clear();
  std::size_t size() const { return count; }
  const Sample& sample(std::size_t index) const;

 private:
  // Include both endpoints of a full five-minute window.
  static constexpr std::size_t Capacity = WindowMs / SampleIntervalMs + 1;
  void discardOldest();

  std::array<Sample, Capacity> samples{};
  std::size_t first = 0;
  std::size_t count = 0;
};
