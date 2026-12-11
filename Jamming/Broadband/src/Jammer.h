#pragma once

#include <cstdint>
#include "NrfTransceiver.h"

// Default number of transceivers - set this to how many you'll use max
// Options: 1, 2, 3, 4, or 5 (all)
#ifndef JAMMERS_COUNT
#define JAMMERS_COUNT 1
#endif

class Jammer {
 public:
  using StopRequest = bool (*)();

  static constexpr int MaxTransceivers = 5;
  static constexpr int MaxChannels = 25;
  static constexpr uint32_t JamDurationMs = 150;
  static constexpr uint32_t MinChannel = 1;
  static constexpr uint32_t MaxChannel = 25;

  static_assert(JAMMERS_COUNT >= 1 && JAMMERS_COUNT <= MaxTransceivers,
                "JAMMERS_COUNT must be between 1 and 5");
  static constexpr uint8_t getTransceiverCount() { return JAMMERS_COUNT; }

  explicit Jammer(StopRequest stopRequested) : stopRequested(stopRequested) {}

  void begin();
  void startJamming(uint8_t numTransceivers);
  bool setActiveCount(uint8_t count);
  bool stopIfRequested();
  bool isJamming() const { return jamming; }
  void jam();

 private:
  static constexpr uint32_t SessionDurationMs = 45 * 1000UL;
  static bool continueRadioWork(void* context);

  uint8_t getRandomChannel() const;
  void sendNoise(uint8_t txIndex, uint8_t channel);
  void stop(const char* message);
  void stopTransceivers();

  StopRequest stopRequested;
  NrfTransceiver transceivers[MaxTransceivers];
  uint8_t numTransceivers = 0;
  bool jamming = false;
  uint32_t nextJamMs = 0;
  uint32_t sessionStartedMs = 0;
};
