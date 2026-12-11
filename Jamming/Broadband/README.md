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

### Config

- Set **JAMMERS_COUNT** in PlatformIO.ini build_flags (1-5)
  - **1** — Safe for living room, one channel at a time
  - **2** — Small room / office, minimal overlap
  - **3** — Medium apartment / small testing area
  - **4-5** — Large space or outside testing
- Change at runtime via Serial: type `a`, enter new count (1-current max)

### Build

1. **Breadboard** with **Power Module**
2. Mount **ESP32-WROOM-32** on breadboard
3. Wire **5× nRF24L01+** (PA/LNA) via SPI
   - Share MOSI(23), CLK(18/19)
   - Each has own CE(5,6,7,44,13)
4. Wire **switch** to power rail
5. Connect **SSD1306 OLED** (optional status)

---

### Code

- Set JAMMERS_COUNT in PlatformIO.ini build_flags (1-5)
  - 1 — Safe for living room, one channel at a time
  - 2 — Small room / office, minimal overlap
  - 3 — Medium apartment / small testing area
  - 4-5 — Large space or outside testing
- Change at runtime via Serial: type `a`, enter new count (1-current max)
- Jammer controls how many nRFs blast simultaneously
- Read JAMMERS_COUNT from platform config
- Each transceiver gets unique random channel(s) from **25 channels** for full broadband coverage!
- Microcontroller generates noise bursts across 2.4 GHz band
- Random timing and patterns avoid predictability

---

## Test

### Start

```bash
pio run --monitor
```

Then in Serial monitor:
- Type `s` to start jamming
- Or wait 3 seconds for auto-start

### Commands

- **s/S** — Start jamming
- **a/A** — Change active transceiver count (enter 1-current max)
- **c/C** — Show the configured maximum and measurement availability
- **h/?** — Print help
- Any other key during countdown cancels start

### Auto-stop

The current firmware does not enforce the 30-second cutoff. The serial stop handler and timer are both blocked by the transmit loop.

---

## TODO

1. Analyze if this can be done without the transcievers at least somewhat well (like 2 meters of MULTIBAND are enbough!). Range can be low, but reliabiltiy and fucntion across bands no!
   - Basically want code that does this on a simple standalone ESP
2. 
