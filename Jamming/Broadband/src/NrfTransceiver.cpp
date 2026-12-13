#include "NrfTransceiver.h"
#include <Arduino.h>
#include <SPI.h>

// NrfTransceiver constructor initializes with radio index
NrfTransceiver::NrfTransceiver(uint8_t index) {
  this->csnPin = (index < 5) ? RADIO_CSN_PINS[index] : UINT8_MAX;
  this->cePin = (index < 5) ? RADIO_CE_PINS[index] : UINT8_MAX;
}

void NrfTransceiver::begin(ContinueWork continueWork, void* context) {
  pinMode(csnPin, OUTPUT);
  pinMode(cePin, OUTPUT);

  // Initialize CSN to HIGH (inactive state), CE to LOW (standby mode)
  digitalWrite(csnPin, HIGH);
  digitalWrite(cePin, LOW);
  
  delayMicroseconds(100);
}

void NrfTransceiver::start() {
  if (!running && cePin >= 0) {
    running = true;
    digitalWrite(cePin, HIGH);  // Enable chip for transmission mode
  }
}

void NrfTransceiver::stop() {
  running = false;
  // Reset both CE and CSN to inactive states to avoid bus conflicts
  if (cePin != UINT8_MAX) {
    digitalWrite(cePin, LOW);
  }
  if (csnPin != UINT8_MAX) {
    digitalWrite(csnPin, HIGH);
  }
}

// Set operating channel (1-25 for 2.4 GHz ISM band) using hardware SPI
bool NrfTransceiver::setChannel(uint8_t channel, ContinueWork continueWork, void* context) {
  if (channel < 1 || channel > 25) return false;
  
  uint8_t freqByte = (channel <= 25) ? (channel + 2) : 25;
  
  // Check for abort at start before deselecting
  if (!continueWork(context)) return false;
  
  digitalWrite(csnPin, LOW);         // Pull CSN low to activate this chip
  
  // nRF24L01+ RF_CH command: write address (0x6B) + channel byte
  uint8_t spiCmd[2] = {0x6B, freqByte};
  
  for (size_t byteIdx = 0; byteIdx < sizeof(spiCmd); ++byteIdx) {
    // Check for abort before each bit transfer
    if (!continueWork(context)) return false;
    
    for (int bit = 7; bit >= 0; --bit) {
      // Check for abort before setting CE low
      if (!continueWork(context)) return false;
      
      bool mosiValue = (spiCmd[byteIdx] >> bit) & 1;
      
      // Transfer one bit using hardware SPI with proper CS/CE handling
      digitalWrite(cePin, LOW);
      
      if (!continueWork(context)) return false;
      
      // Deselect during bit transfer to prevent bus conflicts
      digitalWrite(csnPin, HIGH);
      
      // Transfer one byte via hardware SPI (ESP32 does MSB-first)
      SPI.transfer(mosiValue ? 0xFF : 0x00);
      
      if (!continueWork(context)) return false;
    }
    
    if (byteIdx < sizeof(spiCmd) - 1) {
      // Check stop condition before raising CE
      if (!continueWork(context)) return false;
      
      digitalWrite(cePin, HIGH);       // Deselect before pause
      delayMicroseconds(50);
    }
  }
  
  digitalWrite(csnPin, HIGH);           // Deselect after successful setup for shared bus
  return true;
}

// Send packet once using hardware SPI
void NrfTransceiver::sendPacket(const void* data, size_t len,
                                ContinueWork continueWork, void* context) {
  if (!running || cePin == UINT8_MAX) return;
  
  for (size_t i = 0; i < len; ++i) {
    // Check for abort before each byte transfer
    if (!continueWork(context)) return;
    
    // Select this chip by pulling CSN low
    digitalWrite(csnPin, LOW);
    
    // Check stop condition before data transfer
    if (!continueWork(context)) {
      digitalWrite(csnPin, HIGH);
      return;
    }
    
    SPI.transfer(static_cast<const uint8_t*>(data)[i]);
    
    // Deselect after each byte to avoid bus conflicts on multi-radio setup
    digitalWrite(csnPin, HIGH);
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
