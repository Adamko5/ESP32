#pragma once

#include <cstddef>
#include <cstdint>

// SPI pin definitions for ESP32-WROOM-32 with multiple nRF24L01+ transceivers
// ESP32-WROOM-32 pinout (avoid GPIO 6,7,44 - flash memory uses them):
#define SPI_SCK_BASE 18  // Multiple nRF24L01+ share SCK via chip-select multiplexing
#define SPI_MOSI_PIN 23  // Single MOSI for shared clock/data line
// CE pin assignments per hardware wiring diagram: GPIOs that don't conflict with flash
static const uint8_t CE_PINS[] = {5, 13, 14, 15, 16};  // Avoid 6,7 (flash clk/data), 44 (doesn't exist)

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
