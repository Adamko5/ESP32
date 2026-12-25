#include <Arduino.h>

#include "src/BatteryCharger.h"
#include "src/MeterDisplay.h"
#include "src/SignalHistory.h"
#include "src/WifiScanner.h"

// Rotary encoder and side button on the original T-Embed CC1101 Plus.
constexpr uint8_t EncoderA = 4;
constexpr uint8_t EncoderB = 5;
constexpr uint8_t EncoderClick = 0;
constexpr uint8_t SideButton = 6;
constexpr int MaxNetworks = 48;
constexpr uint8_t MissesBeforeChannelSearch = 3;

class PushButton {
 public:
  explicit PushButton(uint8_t pin) : pin(pin) {}

  void begin() { pinMode(pin, INPUT_PULLUP); }

  bool pressed(uint32_t now) {
    bool down = digitalRead(pin) == LOW;
    if (down != rawDown) {
      rawDown = down;
      changedAt = now;
    }
    if (down == stableDown || now - changedAt < 25) return false;
    stableDown = down;
    return stableDown;
  }

 private:
  uint8_t pin;
  bool rawDown = false;
  bool stableDown = false;
  uint32_t changedAt = 0;
};

static PushButton dial(EncoderClick);
static PushButton back(SideButton);
static WifiScanner scanner;
static SignalHistory history;
static AccessPoint networks[MaxNetworks];
static AccessPoint target;
static int networkCount = 0;
static int selected = 0;
static bool tracking = false;
static bool chargerReady = false;
static uint32_t scanStarted = 0;
static uint8_t missedReadings = 0;
static uint8_t lastEncoder = 0;
static int8_t encoderSteps = 0;

static uint8_t readEncoder() {
  return (digitalRead(EncoderA) << 1) | digitalRead(EncoderB);
}

static int dialMovement() {
  // A full dial detent crosses four quadrature transitions.
  static constexpr int8_t transitions[] = {0, 1, -1, 0, -1, 0, 0, 1,
                                           1, 0, 0, -1, 0, -1, 1, 0};
  uint8_t position = readEncoder();
  encoderSteps += transitions[(lastEncoder << 2) | position];
  lastEncoder = position;
  if (encoderSteps > -4 && encoderSteps < 4) return 0;
  int direction = encoderSteps > 0 ? 1 : -1;
  encoderSteps = 0;
  return direction;
}

static void showScanningPicker() {
  networkCount = 0;
  selected = 0;
  MeterDisplay::drawPicker(networks, networkCount, selected, "Scanning...");
}

static void startScan(uint32_t now) {
  scanStarted = now;
  if (!tracking) showScanningPicker();
  scanner.start(tracking ? target.channel : 0);
}

static void finishScan(uint32_t now) {
  if (tracking) {
    std::optional<int16_t> rssi;
    if (const auto reading = scanner.readSignal(target.bssid)) {
      rssi = reading->rssi;
      target.channel = reading->channel;
      missedReadings = 0;
    } else if (target.channel != 0 && ++missedReadings >= MissesBeforeChannelSearch) {
      // The AP may have moved to another channel. Search all channels until it returns.
      target.channel = 0;
    }
    history.record(now, rssi);
    const char* status = "Sampling every 1 s";
    if (scanner.failed()) status = "Scan failed. Retrying shortly.";
    else if (!rssi) status = "Access point out of view";
    MeterDisplay::drawMeter(target, rssi, history, now, status);
  } else {
    if (!scanner.coversAllChannels()) {
      // Back was pressed during a tracking scan. Populate the picker with a full scan.
      scanner.releaseResults();
      startScan(now);
      return;
    }
    networkCount = scanner.readAccessPoints(networks, MaxNetworks);
    selected = 0;
    const char* status = nullptr;
    if (scanner.failed()) status = "Scan failed. Press side to retry.";
    else if (networkCount == 0) status = "No networks found. Press side to retry.";
    MeterDisplay::drawPicker(networks, networkCount, selected, status);
  }
  scanner.releaseResults();
}

void setup() {
  Serial.begin(115200);
  chargerReady = BatteryCharger::configure();
  MeterDisplay::begin();
  if (!chargerReady) {
    Serial.println("Battery charger setup failed. Unplug USB and restart.");
    MeterDisplay::drawPicker(networks, 0, 0, "Charger setup failed. Unplug USB and restart.");
    return;
  }
  Serial.printf("Wi-Fi Signal Meter ready. Sample interval: %lu ms. Battery charge limit: at most 640 mA.\n",
                static_cast<unsigned long>(SignalHistory::SampleIntervalMs));
  pinMode(EncoderA, INPUT_PULLUP);
  pinMode(EncoderB, INPUT_PULLUP);
  lastEncoder = readEncoder();
  dial.begin();
  back.begin();
  scanner.begin();
  startScan(millis());
}

void loop() {
  if (!chargerReady) {
    delay(250);
    return;
  }
  uint32_t now = millis();
  int movement = dialMovement();
  bool choose = dial.pressed(now);
  history.expire(now);

  if (back.pressed(now)) {
    tracking = false;
    history.clear();
    if (scanner.busy()) showScanningPicker();
    else startScan(now);
  } else if (!tracking && !scanner.busy() && networkCount > 0) {
    if (choose) {
      target = networks[selected];
      tracking = true;
      missedReadings = 0;
      history.clear();
      MeterDisplay::drawMeter(target, target.rssi, history, now, "Scanning for the first reading...");
      startScan(now);
    } else if (movement != 0) {
      selected = (selected + movement + networkCount) % networkCount;
      MeterDisplay::drawPicker(networks, networkCount, selected);
    }
  }

  if (scanner.poll()) {
    finishScan(millis());
  } else if (tracking && !scanner.busy() && now - scanStarted >= SignalHistory::SampleIntervalMs) {
    startScan(now);
  }
  delay(2);
}
