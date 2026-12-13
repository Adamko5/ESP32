# ESP32-WROOM-32 development board

Dual-core Xtensa LX6 up to 240 MHz · 520 KB SRAM · 4 MB flash · 2.4 GHz Wi-Fi 4 · Bluetooth Classic + BLE 4.2

**Carrier** — USB-C with CH340C. Exact board and header order unknown. Match the printed GPIO labels before wiring. Module supply 3.0–3.6 V, GPIO logic 3.3 V.

## Module pad map

Top view, antenna up. Use **GPIO numbers** in firmware. Pad numbers describe the soldered module only.

| Left pad | Signal | Right pad | Signal |
| ---: | --- | ---: | --- |
| 1 | GND | 38 | GND |
| 2 | 3V3 | 37 | GPIO23 |
| 3 | EN (low resets) | 36 | GPIO22 |
| 4 | GPIO36 / VP | 35 | GPIO1 / TX0 |
| 5 | GPIO39 / VN | 34 | GPIO3 / RX0 |
| 6 | GPIO34 | 33 | GPIO21 |
| 7 | GPIO35 | 32 | NC |
| 8 | GPIO32 | 31 | GPIO19 |
| 9 | GPIO33 | 30 | GPIO18 |
| 10 | GPIO25 | 29 | GPIO5 |
| 11 | GPIO26 | 28 | GPIO17 |
| 12 | GPIO27 | 27 | GPIO16 |
| 13 | GPIO14 | 26 | GPIO4 |
| 14 | GPIO12 | 25 | GPIO0 / BOOT |

| Bottom pad, left to right | 15 | 16 | 17 | 18 | 19 | 20 | 21 | 22 | 23 | 24 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Signal | GND | GPIO13 | GPIO9 | GPIO10 | GPIO11 | GPIO6 | GPIO7 | GPIO8 | GPIO15 | GPIO2 |

Center pad 39 is GND. **Reserve pads 17–22 (GPIO6–11) for onboard flash.**

## GPIO selection

| Function | GPIO numbers |
| --- | --- |
| Arduino `esp32` defaults | I²C SDA 21, SCL 22 · SPI SCK 18, MOSI 23, MISO 19, SS 5 |
| Serial console | TX 1, RX 3 shared with USB-to-UART |
| ADC1 | 32, 33, 34, 35, 36, 39. Use for analog input with Wi-Fi active. |
| ADC2 | 0, 2, 4, 12–15, 25–27. Wi-Fi can block ADC2 reads. |
| DAC outputs | 25, 26 |
| Input only | 34, 35, 36, 39 lack internal pull-ups and pull-downs |
| Sampled at reset | 0, 2, 5, 12, 15. Keep 0 high for normal boot. Pulling 12 high can select 1.8 V flash power and prevent boot. |

[Module datasheet, pp. 8–13](https://documentation.espressif.com/esp32-wroom-32_datasheet_en.pdf#page=9) · [GPIO limits](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/gpio.html) · [Arduino defaults](https://github.com/espressif/arduino-esp32/blob/master/variants/esp32/pins_arduino.h)
