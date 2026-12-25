#include "MeterDisplay.h"

#include <Adafruit_ST7789.h>
#include <SPI.h>

#include "SignalHistory.h"
#include "WifiScanner.h"

namespace {

// Original LILYGO T-Embed CC1101 Plus display and shared SPI bus.
constexpr uint8_t DisplayCs = 41;
constexpr uint8_t DisplayDc = 16;
constexpr uint8_t Backlight = 21;
constexpr uint8_t SpiClock = 11;
constexpr uint8_t SpiMiso = 10;
constexpr uint8_t SpiMosi = 9;
constexpr uint8_t OtherSpiChipSelects[] = {13, 12, 44};  // microSD, CC1101, nRF24

constexpr int RowsPerPage = 6;
constexpr uint16_t Background = 0x0862;
constexpr uint16_t Secondary = 0x94D5;
constexpr uint16_t Grid = 0x29A9;
constexpr uint16_t Accent = 0x4FF2;

constexpr int GraphLeft = 34;
constexpr int GraphRight = 307;
constexpr int GraphBottom = 146;
constexpr int MinRssi = -100;
constexpr int MaxRssi = -30;

Adafruit_ST7789 screen(DisplayCs, DisplayDc, -1);

int graphY(int rssi) {
  return GraphBottom - (constrain(rssi, MinRssi, MaxRssi) - MinRssi);
}

}  // namespace

namespace MeterDisplay {

void begin() {
  pinMode(Backlight, OUTPUT);
  digitalWrite(Backlight, LOW);
  for (uint8_t pin : OtherSpiChipSelects) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, HIGH);
  }
  SPI.begin(SpiClock, SpiMiso, SpiMosi, DisplayCs);
  screen.init(170, 320);
  screen.setRotation(1);  // Landscape with the dial on the right.
  screen.setTextWrap(false);
  screen.fillScreen(Background);
  // A steady high enables the AW9364 backlight at its initial brightness.
  digitalWrite(Backlight, HIGH);
}

void drawPicker(const AccessPoint* networks, int count, int selected, const char* status) {
  screen.fillScreen(Background);
  screen.setTextColor(Accent);
  screen.setTextSize(2);
  screen.setCursor(8, 8);
  screen.print("Pick a 2.4 GHz AP");
  screen.setTextSize(1);
  screen.setCursor(8, 29);
  screen.setTextColor(Secondary);
  screen.print(status ? status : "Name                              AP ID / RSSI");

  int first = selected / RowsPerPage * RowsPerPage;
  for (int i = first; i < min(first + RowsPerPage, count); ++i) {
    const AccessPoint& network = networks[i];
    int y = 44 + (i - first) * 17;
    if (i == selected) screen.fillRect(4, y - 3, 312, 15, Grid);
    screen.setTextColor(i == selected ? Accent : ST77XX_WHITE);
    screen.setCursor(8, y);
    screen.print(network.name);
    screen.setCursor(214, y);
    screen.printf("%02X%02X  %d dBm", network.bssid[4], network.bssid[5], network.rssi);
  }
  screen.setCursor(8, 157);
  screen.setTextColor(Secondary);
  screen.print("Turn: pick  Click: measure  Side: rescan");
}

void drawMeter(const AccessPoint& target, std::optional<int16_t> rssi,
               const SignalHistory& history, uint32_t now, const char* status) {
  screen.fillScreen(Background);
  screen.setCursor(8, 8);
  screen.setTextSize(1);
  screen.setTextColor(Secondary);
  screen.printf("%s  [%02X%02X]", target.name, target.bssid[4], target.bssid[5]);
  screen.setCursor(8, 25);
  screen.setTextColor(Accent);
  screen.setTextSize(3);
  if (rssi) screen.printf("%d dBm", *rssi);
  else screen.print("No signal");

  screen.setTextSize(1);
  screen.setTextColor(Secondary);
  screen.setCursor(8, 59);
  screen.print(status);
  for (int level = MaxRssi; level >= MinRssi; level -= 10) {
    int y = graphY(level);
    screen.setCursor(4, y - 3);
    screen.print(level);
    screen.drawFastHLine(GraphLeft, y, GraphRight - GraphLeft + 1, Grid);
  }

  bool havePrevious = false;
  int previousX = 0;
  int previousY = 0;
  for (std::size_t i = 0; i < history.size(); ++i) {
    const SignalHistory::Sample& sample = history.sample(i);
    if (!sample.rssi) {
      havePrevious = false;
      continue;
    }
    uint32_t age = now - sample.time;
    int offset = static_cast<int>(age * (GraphRight - GraphLeft) / SignalHistory::WindowMs);
    int x = GraphRight - offset;
    int y = graphY(*sample.rssi);
    if (havePrevious) screen.drawLine(previousX, previousY, x, y, Accent);
    screen.fillCircle(x, y, 1, Accent);
    previousX = x;
    previousY = y;
    havePrevious = true;
  }
  screen.setCursor(GraphLeft, 157);
  screen.print("-5 min");
  screen.setCursor(137, 157);
  screen.print("Side: back");
  screen.setCursor(290, 157);
  screen.print("Now");
}

}  // namespace MeterDisplay
