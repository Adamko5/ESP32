# ESP32-C6-DevKitC-1-N8

ESP32-C6-WROOM-1 · RISC-V up to 160 MHz · 512 KB main SRAM · 8 MB flash · no PSRAM · PCB antenna

2.4 GHz Wi-Fi 6 · Bluetooth LE 5 · IEEE 802.15.4 (Zigbee / Thread) · 3.3 V GPIO

## Header map

Component side up, antenna at top, USB-C ports at bottom. Rows count down from the antenna. Use **GPIO numbers** in firmware. NC means unconnected.

| Row | J1 left | J3 right |
| ---: | --- | --- |
| 1 | 3V3 | GND |
| 2 | RST (low resets) | GPIO16 / TX0 |
| 3 | GPIO4 | GPIO17 / RX0 |
| 4 | GPIO5 | GPIO15 |
| 5 | GPIO6 | GPIO23 |
| 6 | GPIO7 | GPIO22 |
| 7 | GPIO0 | GPIO21 |
| 8 | GPIO1 | GPIO20 |
| 9 | GPIO8 / RGB LED | GPIO19 |
| 10 | GPIO10 | GPIO18 |
| 11 | GPIO11 | GPIO9 / BOOT |
| 12 | GPIO2 | GND |
| 13 | GPIO3 | GPIO13 / USB D+ |
| 14 | 5V | GPIO12 / USB D− |
| 15 | GND | GND |
| 16 | NC | NC |

## GPIO selection

- **Arduino `esp32c6` defaults** — I²C SDA 23, SCL 22 · SPI SCK 21, MOSI 19, MISO 20, SS 18.
- **Analog** — GPIO0–6 map directly to ADC1 channels 0–6 (12-bit). Low-power I²C shares GPIO6 (SDA) and GPIO7 (SCL).
- **USB-C** — Left port uses the UART bridge on GPIO16/17. Right port uses native USB Serial/JTAG on GPIO12/13. Reassigning those pins disconnects the corresponding interface.
- **Reset** — GPIO4, 5, 8, 9 and 15 are strapping pins. GPIO9 high boots the application. Download mode needs GPIO9 low and GPIO8 high. GPIO8 drives an addressable RGB LED.
- **Power** — Choose USB, 5V + GND, or regulated 3V3 + GND. Keep J5 fitted for normal USB operation.

[DevKitC-1 guide and header diagram](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32c6/esp32-c6-devkitc-1/user_guide.html#header-block) · [Boot modes](https://docs.espressif.com/projects/esptool/en/latest/esp32c6/advanced-topics/boot-mode-selection.html) · [Arduino defaults](https://github.com/espressif/arduino-esp32/blob/master/variants/esp32c6/pins_arduino.h)
