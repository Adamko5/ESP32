#include "Jammer.h"
#include <Arduino.h>
#include <SPI.h>
#include <cstring>
#include <cstdlib>

void Jammer::begin() {
  // Initialize SPI for all transceivers (they share MOSI)
  SPI.begin();
  
  // Initialize all transceiver objects with their respective pin configurations
  // ESP32-WROOM-32: avoid GPIO 6,7,44 (flash memory uses them)
  // CE pins use: 5, 13, 14, 15, 16 (avoiding 6,7 flash pins and non-existent 44)
  uint8_t ceIndex = 0;
  for (int i = 0; i < Jammer::MaxTransceivers; ++i) {
    // Alternate clock pins to avoid hardware SPI limitations
    uint8_t clkPin = (i % 2 == 0) ? SPI_SCK_BASE : 19;  // 18 or 19 for clock
    
    uint8_t cePin = CE_PINS[ceIndex++];
    
    transceivers[i].begin(SPI_MOSI_PIN, clkPin, cePin);
  }
}

uint8_t Jammer::getRandomChannel() const {
  return static_cast<uint8_t>(MinChannel + rand() % (MaxChannel - MinChannel + 1));
}

void Jammer::sendNoise(uint8_t txIndex, uint8_t channel) {
  if (txIndex >= Jammer::MaxTransceivers) return;

  NrfTransceiver& tx = transceivers[txIndex];

  // Generate random noise packet
  uint8_t noise[32];
  memset(noise, 0xFF, sizeof(noise));

  // Use channel-specific seed to create different noise patterns per transceiver
  uint32_t seed = (static_cast<uint32_t>(channel) << 16) | tx.getCePin();
  
  // Generate pseudo-random noise for each byte position
  for (int i = 0; i < sizeof(noise); ++i) {
    // Create a mix of static and random data
    uint8_t value = (noise[i] & 0x3F) | ((seed & 0x7F) << 1) | ((i * 7 + txIndex) & 1);
    if ((millis() / 1000) % 2 == 0) {
      value = (value * 17) % 256;
    }
    noise[i] = value;
  }

  tx.sendPacket(noise, sizeof(noise), continueRadioWork, this);
}

void Jammer::startJamming(uint8_t count) {
  if (jamming) return;
  sessionStartedMs = millis();
  jamming = true;
  if (setActiveCount(count)) {
    Serial.printf("--- Session started (configured transceivers: %d) ---\n", numTransceivers);
  }
}

bool Jammer::setActiveCount(uint8_t count) {
  if (stopIfRequested()) return false;
  if (count < 1 || count > getTransceiverCount()) {
    stop("--- Stopped: invalid transceiver count ---");
    return false;
  }

  stopTransceivers();
  numTransceivers = count;
  for (uint8_t i = 0; i < count; ++i) {
    if (stopIfRequested()) return false;
    if (!transceivers[i].setChannel(getRandomChannel(), continueRadioWork, this)) {
      if (jamming) stop("--- Stopped: radio setup aborted ---");
      return false;
    }
  }

  if (stopIfRequested()) return false;
  nextJamMs = millis() + JamDurationMs;
  return true;
}

void Jammer::stop(const char* message) {
  jamming = false;
  stopTransceivers();
  numTransceivers = 0;
  Serial.println(message);
}

void Jammer::stopTransceivers() {
  for (uint8_t i = 0; i < numTransceivers; ++i) {
    transceivers[i].stop();
  }
}

void Jammer::jam() {
  if (stopIfRequested()) return;
  const uint32_t now = millis();
  if (static_cast<int32_t>(now - nextJamMs) <= 0) return;

  for (uint8_t i = 0; i < numTransceivers; ++i) {
    if (stopIfRequested()) return;
    sendNoise(i, getRandomChannel());
  }
  nextJamMs = millis() + JamDurationMs;
}

bool Jammer::stopIfRequested() {
  if (!jamming) return true;

  if (static_cast<uint32_t>(millis() - sessionStartedMs) >= SessionDurationMs) {
    stop("--- Stopped: 30-second cutoff ---");
  } else if (stopRequested()) {
    stop("--- Stop requested ---");
  }
  return !jamming;
}

bool Jammer::continueRadioWork(void* context) {
  return !static_cast<Jammer*>(context)->stopIfRequested();
}
