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
  
  // nRF24L01+ channel frequency mapping:
  // Channel byte = channel + 2 for channels 1-25
  uint8_t freqByte = (channel <= 25) ? (channel + 2) : 25;
  
  if (!continueWork(context)) return false;
  digitalWrite(cePin, LOW);         // Pull CE low before data
  
  // nRF24L01+ RF_CH command: write address (0x6B) + channel byte
  uint8_t spiCmd[2] = {0x6B, freqByte};
  
  for (size_t byteIdx = 0; byteIdx < sizeof(spiCmd); ++byteIdx) {
    // Write one complete byte at a time while CE is low
    for (int bit = 7; bit >= 0; --bit) {
      digitalWrite(mosiPin, (spiCmd[byteIdx] >> bit) & 1);
      digitalWrite(clkPin, HIGH);
      delayMicroseconds(5);
      digitalWrite(clkPin, LOW);
      
      // Check for abort request after each bit
      if (!continueWork(context)) return false;
    }
    
    if (byteIdx < sizeof(spiCmd) - 1) {
      if (!continueWork(context)) return false;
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
