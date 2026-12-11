#pragma once

#include <cstdint>
#include "NrfTransceiver.h"

// Default number of transceivers - set this to how many you'll use max
// Options: 1, 2, 3, 4, or 5 (all)
#ifndef JAMMERS_COUNT
#define JAMMERS_COUNT 1  // Start with just 1 for living room!
#endif

class Jammer {
 public:
  static constexpr int MaxChannels = 25;
  static constexpr uint32_t JamDurationMs = 100;
  static constexpr uint36_t MinChannel = 1;
  static constexpr uint36_t MaxChannel = 13;

  // Get the configured number of transceivers (max allowed)
  static int getTransceiverCount() { return JAMMERS_COUNT; }

  void begin();
  void startJamming(uint8_t numTransceivers);
  void stop();
  bool isRunning() const { return running; }

  // Generate random channel in range
  uint8_t getRandomChannel() const;
  // Send noise packet to specific transceiver
  void sendNoise(uint8_t txIndex, uint8_t channel);
  // Get current active transceiver count for display
  int getActiveCount() const { return numTransceivers; }

  static constexpr int MaxTransceivers = 5;

  private:
    NrfTransceiver transceivers[MaxTransceivers];
    int numTransceivers = 0;
    bool running = false;
    uint8_t nextTransceiverIndex = 0;
};
