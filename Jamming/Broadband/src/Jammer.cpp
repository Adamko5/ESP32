#include "Jammer.h"
#include <cstring>
#include <cstdlib>

// Maximum transceivers available on ESP32-WROOM-32
#define MAX_ACTIVE 5

void Jammer::begin() {
  // Initialize SPI for all transceivers (they share MOSI/CLK)
  SPI.begin();
  
  // Initialize all transceiver objects with their respective pin configurations
  // Correct wiring for ESP32-WROOM-32 with 5× nRF24L01+ modules
  for (int i = 0; i < Jammer::MaxTransceivers; ++i) {
    uint8_t clk = SPI_SCK_BASE + (i % 2);  // Alternate between pins 18 and 19
    uint8_t ce = CE_PINS[i];                // Hardware-mapped CE pin assignments
    
    transceivers[i].begin(SPI_MOSI_PIN, clk, ce);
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

  tx.sendPacket(noise, sizeof(noise));
}

void Jammer::startJamming(uint8_t numTransceivers) {
  if (numTransceivers > MAX_ACTIVE) numTransceivers = MAX_ACTIVE;
  if (numTransceivers < 1) numTransceivers = 1;

  jamming = true;
  this->numTransceivers = numTransceivers;

  Serial.println();
  Serial.print("--- Jamming Active ---");
  Serial.printf(" (transceivers: %d)\n", numTransceivers);

  // Configure each transceiver with its assigned channel
  for (uint8_t i = 0; i < numTransceivers; ++i) {
    uint8_t channel = getRandomChannel();
    transceivers[i].setChannel(channel);
  }
  
  // Schedule first jam burst in 50ms to give setup time
  nextJamMs = millis() + 50UL;
  timeoutMs = millis() + (30 * 1000UL);  // Set 30s auto-stop timer
}

void Jammer::stop() {
  jamming = false;
  
  // Reset timeout when stopping
  timeoutMs = 0;
  
  // Immediately shut down all transceivers
  for (uint8_t i = 0; i < numTransceivers; ++i) {
    transceivers[i].stop();
  }
  
  Serial.println("--- Stop requested ---");
}

void Jammer::jam() {
  if (!jamming || nextJamMs <= millis()) {
    // Send noise from each active transceiver in sequence
    for (uint8_t i = 0; i < numTransceivers; ++i) {
      uint8_t channel = getRandomChannel();
      sendNoise(i, channel);
    }
    // Schedule next burst
    nextJamMs = millis() + JamDurationMs;
  }
}

void Jammer::checkTimeout() {
  if (!jamming) return;
  
  if (timeoutMs <= millis()) {
    // Timeout expired - set jamming to false so main loop can handle stop
    jamming = false;
  }
}
