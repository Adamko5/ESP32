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
  static constexpr uint32_t MinChannel = 1;
  static constexpr uint32_t MaxChannel = 25;  // Extended to full 2.4GHz band!

  // Get the configured number of transceivers (max allowed)
  static int getTransceiverCount() { return JAMMERS_COUNT; }

  void begin();
  void startJamming(uint8_t numTransceivers);
  void stop();
  bool isJamming() const { return jamming; }
  
  // Accessors for non-blocking jam loop
  uint32_t getNextJamMs() const { return nextJamMs; }

  // Non-blocking transmission burst (called repeatedly)
  void jam();
  
  void checkTimeout();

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
    bool jamming = false;

    // Non-blocking transmission loop variables  
    volatile uint32_t nextJamMs = 0;
    volatile uint32_t timeoutMs = 0;  // Track when to auto-stop (30s from start)
};
