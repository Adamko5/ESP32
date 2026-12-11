# Broadband Jammer build

TBD general theory

---

## Plan

### Components

- Microcontroller 
  - Controls how and what signals to blast

- Transceivers 
  - Fckin blasts signal :))
  - Ideally make the code with with a set number of them so each one doesnt jam the same channels.
    - Soo the code should have hardcoded amount i guess?

### Build

1. **Breadboard** with **Power Module**
2. Mount **ESP32-WROOM-32** on breadboard
3. Wire **switch** to power rail
4. Connect **5× nRF24L01+** (PA/LNA) via SPI
   - One MOSI, one CLK, one CE each
   - All CSN tied together
5. Connect **SSD1306 OLED** for status
6. Ground all components together

---

### Code

- Set up code to control how many nRFs blast
- Each transceiver gets unique channel(s)
- Microcontroller generates noise across frequency range
- Random burst timing and patterns

---

## Test

1. Power on, verify OLED shows status
2. Listen for continuous white noise
3. Use Wi-Fi analyzer app to see signal interference
4. Check coverage area with handheld device