#pragma once

#include <cstddef>
#include <cstdint>

// SPI pin definitions for ESP32-WROOM-32 with up to 5 nRF24L01+ transceivers
// Final Corrected Pin Plan:
// Radio 1: MOSI=GPIO23, SCK=GPIO18, MISO=GPIO19, CSN=GPIO26, CE=GPIO25
// Radio 2: MOSI/SCK/MISO (shared), CSN=GPIO27, CE=GPIO33
// Radio 3: MOSI/SCK/MISO (shared), CSN=GPIO32, CE=GPIO22
// Radio 4: MOSI/SCK/MISO (shared), CSN=GPIO14, CE=GPIO15 (avoiding GPIO12 reset pin)
// Radio 5: MOSI/SCK/MISO (shared), CSN=GPIO16, CE=GPIO17

// Shared SPI pins for all radios
#define SPI_MOSI_PIN 23
#define SPI_SCK_PIN 18
#define SPI_MISO_PIN 19

// Per-radio chip select and enable pins
static const uint8_t RADIO_CSN_PINS[] = {26, 27, 32, 14, 16};  // Radio 1, 2, 3, 4, 5 CSN
static const uint8_t RADIO_CE_PINS[] = {25, 33, 22, 15, 17};   // Radio 1, 2, 3, 4, 5 CE (avoiding GPIO12 reset pin)

class NrfTransceiver {
 public:
  using ContinueWork = bool (*)(void*);

  // Constructor with optional radio index (0=Radio1/CSN26, 1=Radio2/CSN27, 2=Radio3/CSN32)
  explicit NrfTransceiver(uint8_t index = UINT8_MAX);

  void begin(ContinueWork continueWork, void* context);
  void start();
  bool isRunning() const { return running; }
  void stop();
  
  // Send packet once (uses hardware SPI)
  void sendPacket(const void* data, size_t len, ContinueWork continueWork, void* context);
  
  // Start continuous transmission mode (keeps sending packets)
  void beginContinuousTx(const uint8_t* payload, size_t payloadLength);
  
  // Set the operating frequency channel (1-25 for 2.4 GHz ISM band)
  bool setChannel(uint8_t channel, ContinueWork continueWork, void* context);
  void continueTx();

 public:
  // Pin accessors (needed by Jammer for noise generation)
  uint8_t getCsPin() const { return csnPin; }
  uint8_t getCePin() const { return cePin; }

 private:
  uint8_t csnPin = UINT8_MAX;  // Chip select pin (only for index >= 1)
  uint8_t cePin = UINT8_MAX;    // Chip enable pin
  bool running = false;
};
