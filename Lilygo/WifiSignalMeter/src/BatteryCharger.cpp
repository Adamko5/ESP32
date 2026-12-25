#include "BatteryCharger.h"

#include <Wire.h>
#include <optional>

namespace {

// Battery charger on the original LILYGO T-Embed CC1101 Plus.
constexpr int ChargerSda = 8;
constexpr int ChargerScl = 18;
constexpr uint8_t ChargerAddress = 0x6B;
constexpr uint8_t ChargeCurrentRegister = 0x04;
constexpr uint8_t ChargeCurrentMask = 0x7F;
constexpr uint8_t MaxChargeCurrent = 640 / 64;  // BQ25896 ICHG, in 64 mA steps.
constexpr uint8_t TimerControlRegister = 0x07;
constexpr uint8_t I2cWatchdogMask = 0x30;

std::optional<uint8_t> readRegister(uint8_t address) {
  Wire.beginTransmission(ChargerAddress);
  Wire.write(address);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(ChargerAddress, 1) != 1) {
    return std::nullopt;
  }
  return static_cast<uint8_t>(Wire.read());
}

bool writeRegister(uint8_t address, uint8_t value) {
  Wire.beginTransmission(ChargerAddress);
  Wire.write(address);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

}  // namespace

bool BatteryCharger::configure() {
  if (!Wire.begin(ChargerSda, ChargerScl, 100000)) return false;

  const auto current = readRegister(ChargeCurrentRegister);
  if (!current) return false;
  if ((*current & ChargeCurrentMask) > MaxChargeCurrent) {
    const uint8_t limitedCurrent = (*current & ~ChargeCurrentMask) | MaxChargeCurrent;
    if (!writeRegister(ChargeCurrentRegister, limitedCurrent)) return false;
  }

  // The I2C watchdog can restore the factory current. Preserve the charging safety timer setting.
  const auto timer = readRegister(TimerControlRegister);
  if (!timer) return false;
  if ((*timer & I2cWatchdogMask) != 0 &&
      !writeRegister(TimerControlRegister, *timer & ~I2cWatchdogMask)) {
    return false;
  }

  const auto appliedCurrent = readRegister(ChargeCurrentRegister);
  const auto appliedTimer = readRegister(TimerControlRegister);
  return appliedCurrent && (*appliedCurrent & ChargeCurrentMask) <= MaxChargeCurrent &&
         appliedTimer && (*appliedTimer & I2cWatchdogMask) == 0;
}
