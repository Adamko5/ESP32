#pragma once

#include <cstdint>

#define SPI_SCK_BASE 18
#define SPI_MOSI_PIN 23
#define SPI_CS_0 5
#define SPI_CS_1 6
#define SPI_CS_2 7

class NrfTransceiver {
 public:
  void begin(uint8_t mosi, uint8_t clk, uint8_t ce);
  void start();
  bool isRunning() const { return running; }
  void stop();
  void sendPacket(const void* data, size_t len);

 private:
  uint8_t mosiPin = -1;
  uint8_t clkPin = -1;
  uint8_t cePin = -1;
  bool running = false;
};
