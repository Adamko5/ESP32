#include "Jammer.h"
#include <Arduino.h>
#include <SPI.h>
#include <cstring>

Jammer::Jammer(StopRequest stopRequested) : stopRequested(stopRequested) {
  // Initialize transceivers with their index (0, 1, or 2)
  for (int i = 0; i < MaxTransceivers; ++i) {
    transceivers[i] = NrfTransceiver(static_cast<uint8_t>(i));
  }
}

void Jammer::begin() {
  // Initialize hardware SPI with shared MOSI/SCK/MISO
  SPI.begin();  // Uses default pins: SCK=18, MOSI=23, MISO=19
  
  Serial.println("Initializing nRF transceivers...");
  Serial.printf("Configured transceivers: %d (max supported: %d)\n", 
                Jammer::getTransceiverCount(), MaxTransceivers);

  // Initialize all transceiver objects
  for (int i = 0; i < Jammer::MaxTransceivers; ++i) {
    Serial.printf("  Radio %d: CSN=GPIO%d, CE=GPIO%d\n", 
                  i + 1, RADIO_CSN_PINS[i], RADIO_CE_PINS[i]);
    
    transceivers[i].begin(continueRadioWork, this);
  }
  
  Serial.printf("Controller idle. Radio state unverified.\n");
}

uint8_t Jammer::getRandomChannel() const {
  return static_cast<uint8_t>(MinChannel + rand() % (MaxChannel - MinChannel + 1));
}

void Jammer::sendNoise(uint8_t txIndex, uint8_t channel) {
  if (txIndex >= MaxTransceivers) return;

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
  
  // Clamp to maximum available transceivers
  uint8_t maxActive = getTransceiverCount();
  if (count < 1) count = 1;
  if (count > maxActive) count = maxActive;

  stopTransceivers();
  numTransceivers = count;
  
  Serial.printf("Activating %d transceiver(s)\n", numTransceivers);
  
  for (uint8_t i = 0; i < count; ++i) {
    if (stopIfRequested()) return false;
    if (!transceivers[i].setChannel(getRandomChannel(), continueRadioWork, this)) {
      Serial.printf("Warning: Failed to set channel on radio %d\n", i + 1);
      if (jamming) stop("--- Session ended: radio setup aborted ---");
      return false;
    }
  }

  if (stopIfRequested()) return false;
  nextJamMs = millis() + JamDurationMs;
  Serial.printf("Configured transceivers: %d. RF activity unverified.\n", numTransceivers);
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
  Serial.printf("Stop requested for %d transceiver(s). RF shutdown unverified.\n", numTransceivers);
}

void Jammer::jam() {
  if (stopIfRequested()) return;
  
  // Cycle through all active radios sequentially
  for (uint8_t i = 0; i < numTransceivers; ++i) {
    if (stopIfRequested()) return;
    sendNoise(i, getRandomChannel());
  }
  
  nextJamMs = millis() + JamDurationMs;
}

bool Jammer::stopIfRequested() {
  if (!jamming) return true;

  if (static_cast<uint32_t>(millis() - sessionStartedMs) >= SessionDurationMs) {
    stop("--- Session ended: 45-second software deadline reached ---");
  } else if (stopRequested()) {
    stop("--- Stop requested ---");
  }
  return !jamming;
}

bool Jammer::continueRadioWork(void* context) {
  return !static_cast<Jammer*>(context)->stopIfRequested();
}
