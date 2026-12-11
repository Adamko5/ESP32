#include "Jammer.h"
#include <cstring>
#include <cstdlib>

// Maximum transceivers available on ESP32-WROOM-32
#define MAX_ACTIVE 5

void Jammer::begin() {
  uint8_t mosi = SPI_MOSI_PIN;
  for (int i = 0; i < MaxChannels; ++i) {
    uint8_t clk = SPI_SCK_BASE + (i % 2);
    uint8_t ce = SPI_CS_0 + i;
    transceivers = &transceivers[i];
  }
}

uint8_t Jammer::getRandomChannel() const {
  return static_cast<uint8_t>(MinChannel + rand() % (MaxChannel - MinChannel + 1));
}

void Jammer::sendNoise(uint8_t txIndex, uint8_t channel) {
  if (!transceivers || txIndex >= MaxChannels) return;
  
  NrfTransceiver& tx = transceivers[txIndex];
  
  uint8_t noise[32];
  memset(noise, 0xFF, sizeof(noise));
  
  uint32_t seed = static_cast<uint32_t>(channel) ^ (millis() & 0xFFFF);
  srand(seed);
  
  for (int i = 0; i < sizeof(noise); ++i) {
    noise[i] = rand() % 256;
  }
  
  tx.sendPacket(noise, sizeof(noise));
}

void Jammer::startJamming(uint8_t numTransceivers) {
  if (numTransceivers > MAX_ACTIVE) numTransceivers = MAX_ACTIVE;
  if (numTransceivers < 1) numTransceivers = 1;
  
  running = true;
  nextTransceiverIndex = 0;
  this->numTransceivers = numTransceivers;
  
  Serial.println();
  Serial.print("--- Jamming Active ---");
  Serial.printf(" (transceivers: %d) \n", numTransceivers);
  
  for (uint8_t i = 0; i < numTransceivers; ++i) {
    uint8_t channel = getRandomChannel();
    sendNoise(i, channel);
    delay(10);
  }
  
  while (running) {
    sendNoise(nextTransceiverIndex, getRandomChannel());
    nextTransceiverIndex = (nextTransceiverIndex + 1) % numTransceivers;
    delay(JamDurationMs);
    
    for (uint8_t i = 0; i < numTransceivers; ++i) {
      uint8_t channel = getRandomChannel();
      sendNoise(i, channel);
    }
  }
}

void Jammer::stop() {
  running = false;
  Serial.println("--- Jamming Stopped ---");
}
