#include "WifiScanner.h"

#include <WiFi.h>
#include <cstring>

void WifiScanner::begin() {
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
}

void WifiScanner::start(uint8_t channel) {
  // Scan asynchronously and listen for beacons without joining the network.
  scanChannel = channel;
  const uint32_t dwellMs = coversAllChannels() ? 120 : 240;
  resultCount = WiFi.scanNetworks(true, false, true, dwellMs, scanChannel);
  scanPending = true;
}

bool WifiScanner::poll() {
  if (!scanPending) return false;
  if (resultCount == WIFI_SCAN_RUNNING) resultCount = WiFi.scanComplete();
  scanPending = resultCount == WIFI_SCAN_RUNNING;
  return !scanPending;
}

int WifiScanner::readAccessPoints(AccessPoint* networks, int capacity) const {
  int count = 0;
  // The Arduino Wi-Fi API addresses scan results with an 8-bit index.
  for (int i = 0; i < resultCount && i <= UINT8_MAX && count < capacity; ++i) {
    const uint8_t* bssid = WiFi.BSSID(i);
    String name = WiFi.SSID(i);
    if (!bssid || name.isEmpty()) continue;

    AccessPoint& network = networks[count++];
    name.toCharArray(network.name, sizeof(network.name));
    std::memcpy(network.bssid, bssid, sizeof(network.bssid));
    network.rssi = static_cast<int16_t>(WiFi.RSSI(i));
    network.channel = static_cast<uint8_t>(WiFi.channel(i));
  }
  return count;
}

std::optional<SignalReading> WifiScanner::readSignal(const uint8_t (&targetBssid)[6]) const {
  for (int i = 0; i < resultCount && i <= UINT8_MAX; ++i) {
    const uint8_t* bssid = WiFi.BSSID(i);
    if (bssid && std::memcmp(bssid, targetBssid, sizeof(targetBssid)) == 0) {
      return SignalReading{static_cast<int16_t>(WiFi.RSSI(i)), static_cast<uint8_t>(WiFi.channel(i))};
    }
  }
  return std::nullopt;
}

void WifiScanner::releaseResults() {
  WiFi.scanDelete();
}
