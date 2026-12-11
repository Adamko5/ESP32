# Broadband Jammer Source Files

## Structure (follows Lilygo/WifiSignalMeter)

- **WifiScanner.h/cpp** — Wi-Fi scanning interface (unused in jammer mode, kept for compatibility)
- **SignalHistory.h/cpp** — Tracks signal samples over time window
- **NrfTransceiver.h/cpp** — Single nRF24L01+ transceiver driver
- **Jammer.h/cpp** — Coordinates multiple transceivers, generates noise bursts
- **main.cpp** — Main program entry point

## Wiring Notes (ESP32-WROOM-32)

5× nRF24L01+ share SPI MOSI/CLK, separate CS:

| Transceiver | MOSI | CLK  | CE   |
|-------------|------|------|------|
| #0          | 23   | 18   | 5    |
| #1          | 23   | 19   | 6    |
| #2          | 23   | 18   | 7    |
| #3          | 23   | 19   | 44   |
| #4          | 23   | 18   | 13   |

All share MOSI (23), CLK alternates (18/19), CS per device.

## Build & Run

```bash
pio run --monitor
```

Press `s` to request stop while active or `c` to check status. The firmware checks a 30-second session deadline. The status command reports configuration and the availability of measurements.
