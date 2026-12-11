#pragma once

#include <cstddef>
#include <cstdint>

// SPI pin definitions for ESP32-WROOM-32 with multiple nRF24L01+ transceivers
#define SPI_SCK_BASE 18
#define SPI_MOSI_PIN 23
// CE pin assignments (per hardware wiring diagram): 5,6,7,44,13
static const uint8_t CE_PINS[] = {5, 6, 7, 44, 13};

class NrfTransceiver {
 public:
  using ContinueWork = bool (*)(void*);

  void begin(uint8_t mosi, uint8_t clk, uint8_t ce);
  void start();
  bool isRunning() const { return running; }
  void stop();
  
  // Send packet once
  void sendPacket(const void* data, size_t len, ContinueWork continueWork, void* context);
  
  // Start continuous transmission mode (keeps sending packets)
  void beginContinuousTx(const uint8_t* payload, size_t payloadLength);
  
  // Set the operating frequency channel (1-25 for 2.4 GHz ISM band)
  bool setChannel(uint8_t channel, ContinueWork continueWork, void* context);
  void continueTx();

 public:
  // Pin accessors (needed by Jammer for noise generation)
  uint8_t getMosiPin() const { return mosiPin; }
  uint8_t getClkPin() const { return clkPin; }
  uint8_t getCePin() const { return cePin; }

 private:
  uint8_t mosiPin = -1;
  uint8_t clkPin = -1;
  uint8_t cePin = -1;
  bool running = false;
};
