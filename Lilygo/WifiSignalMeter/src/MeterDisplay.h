#pragma once

#include <cstdint>
#include <optional>

struct AccessPoint;
class SignalHistory;

namespace MeterDisplay {

void begin();
void drawPicker(const AccessPoint* networks, int count, int selected, const char* status = nullptr);
void drawMeter(const AccessPoint& target, std::optional<int16_t> rssi,
               const SignalHistory& history, uint32_t now, const char* status);

}  // namespace MeterDisplay
