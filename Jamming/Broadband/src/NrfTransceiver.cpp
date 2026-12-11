#include "NrfTransceiver.h"
#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>

void NrfTransceiver::begin(uint8_t mosi, uint8_t clk, uint8_t ce) {
  mosiPin = mosi;
  clkPin = clk;
  cePin = ce;

  pinMode(mosiPin, OUTPUT);
  pinMode(clkPin, OUTPUT);
  pinMode(cePin, OUTPUT);

  // Initialize CE to LOW (standby mode)
  digitalWrite(cePin, LOW);
  delayMicroseconds(100);
  
  // Note: SPI.begin() is called in main.cpp Jammer::begin()
}

void NrfTransceiver::start() {
  if (!running && cePin >= 0) {
    running = true;
    digitalWrite(cePin, HIGH);  // Enable chip for transmission mode
  }
}

void NrfTransceiver::stop() {
  running = false;
  if (cePin != UINT8_MAX) {
    digitalWrite(cePin, LOW);
  }
}

// Set operating channel (1-25 for 2.4 GHz ISM band)
bool NrfTransceiver::setChannel(uint8_t channel, ContinueWork continueWork, void* context) {
  if (channel < 1 || channel > 25 || !continueWork(context)) return false;
  
  // Use random data pattern for this channel to create broadband noise
  uint8_t freqData[6];
  freqData[0] = channel;              // Channel index
  freqData[1] = channel ^ 0x7F;      // Inverted for scrambling
  
  for (int i = 2; i < 6; ++i) {
    freqData[i] = ((channel * 31 + i * 17) & 0xFF);
  }
  
  // Send frequency configuration via manual SPI
  uint8_t spiCmd[] = {0x0D, 0};       // RF_CH command + CE low
  
  for (int i = 0; i < sizeof(freqData); ++i) {
    digitalWrite(cePin, LOW);         // Pull CE low before SPI
  }
  
  for (size_t byteIdx = 0; byteIdx < sizeof(freqData); ++byteIdx) {
    for (size_t bit = 7; bit >= 0; --bit) {
      // Abort setup if the unsigned index wraps past the start of the byte.
      if (bit >= 8 || !continueWork(context)) return false;
      digitalWrite(mosiPin, (freqData[byteIdx] >> bit) & 1);
      digitalWrite(clkPin, HIGH);
      delayMicroseconds(5);
      digitalWrite(clkPin, LOW);
    }
    if (byteIdx < sizeof(freqData) - 1) {
      digitalWrite(cePin, HIGH);       // Pulse CE between bytes
      delayMicroseconds(50);
    }
  }
  
  if (!continueWork(context)) return false;
  digitalWrite(cePin, HIGH);           // End with CE high
  return true;
}

void NrfTransceiver::sendPacket(const void* data, size_t len,
                                ContinueWork continueWork, void* context) {
  if (!mosiPin || !clkPin || !running) return;
  
  for (size_t i = 0; i < len; ++i) {
    if (!continueWork(context)) return;
    digitalWrite(mosiPin, ((const uint8_t*)data)[i]);
    
    digitalWrite(clkPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(clkPin, LOW);
  }
}

// Placeholder for future library integration
void NrfTransceiver::beginContinuousTx(const uint8_t* payload, size_t payloadLength) {
  // TODO: Implement continuous burst transmission
  running = true;
  // Would use SparkFun library's burst/loop TX here when available
}

void NrfTransceiver::continueTx() {
  // Placeholder - current implementation uses external loop in Jammer
  if (running && cePin >= 0) {
    digitalWrite(cePin, HIGH);  // Keep CE high for continuous transmission
  }
}
