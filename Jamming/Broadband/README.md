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

The firmware checks the 30-second cutoff from the start command, including during radio setup and while waiting at the count prompt. Changing the count keeps the original deadline. The cutoff and manual stop rely on the firmware reaching a stop check. They cannot interrupt a stalled hardware call or confirm RF shutdown.

The current radio setup aborts when its loop reaches an invalid bit index. The controller reports `radio setup aborted` and returns to idle.

---

## TODO

1. Analyze if this can be done without the transcievers at least somewhat well (like 2 meters of MULTIBAND are enbough!). Range can be low, but reliabiltiy and fucntion across bands no!
   - Basically want code that does this on a simple standalone ESP
2. 
