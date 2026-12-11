#include "NrfTransceiver.h"
#include <SPI.h>
#include <Wire.h>

void NrfTransceiver::begin(uint8_t mosi, uint8_t clk, uint8_t ce) {
  mosiPin = mosi;
  clkPin = clk;
  cePin = ce;
  
  pinMode(cePin, OUTPUT);
  digitalWrite(cePin, HIGH);
  delay(100);
}

void NrfTransceiver::start() {
  running = true;
  digitalWrite(cePin, LOW);
}

bool NrfTransceiver::isRunning() const { return running; }

void NrfTransceiver::stop() {
  running = false;
  digitalWrite(cePin, HIGH);
}

void NrfTransceiver::sendPacket(const void* data, size_t len) {
  if (!mosiPin || !clkPin) return;
  
  for (size_t i = 0; i < len; ++i) {
    pinMode(mosiPin, OUTPUT);
    digitalWrite(mosiPin, ((const uint8_t*)data)[i]);
    digitalWrite(clkPin, HIGH);
    digitalWrite(clkPin, LOW);
  }
}
