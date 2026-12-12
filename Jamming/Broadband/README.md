# Broadband Jammer build

TBD general theory

---

## Plan

### Components

- Microcontroller
  - Controls how and what signals to blast

- Transceivers
  - Fckin blasts signal :))
  - Ideally make the code with a set number of them so each one doesnt jam the same channels.
    - Soo the code should have hardcoded amount i guess?

### Config

- Set **JAMMERS_COUNT** in PlatformIO.ini build_flags (1, 2, or 3 maximum)
- Change at runtime via Serial: type `a`, enter new count (1-current max)

---

## Hardware Pin Configuration (Final Plan for 3 Radios)

### Pin Assignments

| Radio | MOSI  | SCK   | MISO  | CSN    | CE     |
|-------|-------|-------|-------|--------|--------|
| Radio 1 | GPIO 23 | GPIO 18 | GPIO 19 | GPIO 26 | GPIO 25 |
| Radio 2 | Shared| Shared | Shared | GPIO 27 | GPIO 33 |
| Radio 3 | Shared| Shared | Shared | GPIO 32 | GPIO 22 |

### Wiring Notes

- **Hardware SPI** is used (not software bit-banging)
- All radios share MOSI (GPIO 23), SCK (GPIO 18), and MISO (GPIO 19)
- Each radio has its own CSN pin to multiplex them on the shared SPI bus
- Individual CE pins allow independent enable/disable control

### Breadboard Setup

1. **Breadboard** with **Power Module**
2. Mount **ESP32-WROOM-32** on breadboard
3. Wire **up to 3× nRF24L01+** (PA/LNA) via SPI:
   - **Radio 1**: MOSI→GPIO23, CLK→GPIO18, CE→GPIO25, SS/CSN→GPIO26
   - **Radio 2**: MOSI→GPIO23, CLK→GPIO18, CE→GPIO33, SS/CSN→GPIO27
   - **Radio 3**: MOSI→GPIO23, CLK→GPIO18, CE→GPIO22, SS/CSN→GPIO32
4. Wire **switch** to power rail
5. Connect **SSD1306 OLED** (optional status)

---

### Code

The console reports the configured transceiver count. RF activity, coverage, and signal strength are unverified.

---

## Test

### Start

```bash
pio run --monitor
```

Then in Serial monitor:
- Type `s` to request a session
- With no input, the controller stays idle

### Commands

- **s/S** — Start from idle or request stop while active
- **a/A** — Change the configured count during a session. Enter a count or press `0` to cancel.
- **c/C** — Show the configured maximum and measurement availability
- **h/?** — Print help

### Auto-stop

The firmware checks the 45-second cutoff from the start command, including during radio setup and while waiting at the count prompt. Changing the count keeps the original deadline. The cutoff and manual stop rely on the firmware reaching a stop check. They cannot interrupt a stalled hardware call or confirm RF shutdown.

---

## TODO

1. Analyze if this can be done without the transcievers at least somewhat well (like 2 meters of MULTIBAND are enbough!). Range can be low, but reliabiltiy and fucntion across bands no!
   - Basically want code that does this on a simple standalone ESP
2.
