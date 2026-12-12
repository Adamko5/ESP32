# nRF24L01+ Radio Pin Configuration (3 Radios)

## Final Corrected Pin Plan

| Radio | MOSI  | SCK   | MISO  | CSN    | CE     |
|-------|-------|-------|-------|--------|--------|
| Radio 1 | GPIO 23 | GPIO 18 | GPIO 19 | GPIO 26 | GPIO 25 |
| Radio 2 | Shared| Shared | Shared | GPIO 27 | GPIO 33 |
| Radio 3 | Shared| Shared | Shared | GPIO 32 | GPIO 22 |

## Key Points

- **Hardware SPI** is used (not software bit-banging)
- All radios share MOSI (GPIO 23), SCK (GPIO 18), and MISO (GPIO 19)
- Each radio has its own CSN (chip select) pin to multiplex them on the shared SPI bus
- Individual CE pins allow independent enable/disable control

## How It Works

1. When sending data, the code pulls CSN low for the target radio
2. Hardware SPI transfers the byte(s) to that specific radio
3. After each transfer, CSN is pulled high again before the next radio
4. This allows all 3 radios to share a single SPI bus without conflicts

## Available Transceiver Counts

You can configure the jammer to use:
- 1, 2, or 3 radios simultaneously (set via 'a/A' command)

Default configuration in `Jammer.h`:
```cpp
#define JAMMERS_COUNT 3  // Use all 3 radios
```

## Testing

To test the configuration:
1. Connect 1-3 nRF24L01+ modules according to the pin table above
2. Upload to ESP32
3. Press 's' in Serial Monitor to start jamming
4. Press 'c' to view detailed pin configuration
5. Each radio will transmit on a different random channel
