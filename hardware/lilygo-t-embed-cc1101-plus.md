# LILYGO T-Embed CC1101 Plus

**Original Plus** — Check the model label. Plus V2 requires its own pin map.

ESP32-S3-WROOM-1 · dual-core LX7 up to 240 MHz · 16 MB flash · 8 MB OPI PSRAM · 2.4 GHz Wi-Fi 4 · BLE 5 · 3.3 V GPIO

## Board wiring

All numbers below are **ESP32-S3 GPIO numbers**. Use these board connections even when a generic ESP32-S3 profile supplies other defaults.

| Device | GPIO assignments |
| --- | --- |
| Rotary encoder | A 4, B 5, center / BOOT 0 (active low) |
| Side button | 6 (active low). RESET is hardware-only. |
| Shared SPI | SCK 11, MOSI 9, MISO 10 |
| ST7789 LCD | CS 41, DC 16, no reset pin. Landscape 320 × 170, no touch. |
| AW9364 backlight | 21, pulse control with 16 levels. Avoid PWM. |
| microSD | SPI CS 13 |
| CC1101 sub-GHz | SPI CS 12, GDO0 3, GDO2 38, RF switches SW1 47 and SW0 48 |
| UART / optional nRF24 | TX 43 and RX 44 double as CE 43 and CS 44. Choose one interface. |
| I²C expansion | SDA 8, SCL 18. Shared with NFC and battery controllers. |
| PN532 NFC | I²C `0x24`, IRQ 17, reset / power-down 45 |
| Battery | BQ27220 gauge `0x55`, BQ25896 charger `0x6B` (7-bit I²C) |
| RGB LEDs | 8 × WS2812, data 14 |
| Infrared | TX 2, RX 1 |
| PDM microphone | Clock 39, data 42 |
| MAX98357A speaker | I²S BCLK 46, LRCLK 40, data 7 |
| Native USB-C | D− 19, D+ 20 |

## Shared resources

- **SPI** — Keep inactive chip selects high (41, 13, 12 and optional 44). Only one device may use the bus at a time.
- **Power** — GPIO15 high powers the CC1101, RGB LEDs and speaker amplifier together. Low disables all three.
- **Stock battery** — 3.7 V, 1300 mAh. LILYGO specifies a fast-charge limit of 640 mA. LilyGoLib sets it at startup. Other firmware must configure the BQ25896 explicitly.
- **Boot** — GPIO0, 3, 45 and 46 are sampled at reset. Release the dial for normal boot.

[LILYGO hardware guide](https://github.com/Xinyuan-LilyGO/LilyGoLib/blob/master/docs/hardware/lilygo-t-embed-plus.md) · [Board definitions](https://github.com/Xinyuan-LilyGO/LilyGoLib/blob/master/arduino/temporary_t_embed_plus/variants/lilygo_tembed_plus/pins_arduino.h) · [ESP32-S3 strapping pins](https://documentation.espressif.com/esp32-s3_datasheet_en.pdf#page=26)
