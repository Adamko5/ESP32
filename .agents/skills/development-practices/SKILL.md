---
name: development-practices
description: Create, modify, review, or test ESP32 firmware in this repository. Covers PlatformIO and Arduino CLI builds, board configuration, embedded C++ structure, timing, memory, and verification.
---

# Development Practices

## Make each project reproducible

Keep the existing project's build system and conventions. For new projects, default to PlatformIO with the Arduino framework. Choose Arduino CLI when the board or a library needs a core version or setup better supported there. Maintain one build configuration per project, with separate targets for board variants.

Run builds from the project directory. Substitute the environment or profile declared in the configuration.

| Tool | Configuration | Entry point | Compile |
| --- | --- | --- | --- |
| PlatformIO | `platformio.ini` | `src/main.cpp` | `pio run -e <environment>` |
| Arduino CLI | `sketch.yaml` | `<folder-name>.ino` | `arduino-cli compile --profile <profile> .` |

- Record the board, flash and partition settings, and relevant USB options in the build configuration. Pin known-working platform and library versions. Check the [Signal Meter profile](../../../Lilygo/WifiSignalMeter/sketch.yaml) for an Arduino example.
- Keep machine-specific ports and credentials local. Ignore generated output directories such as `.pio/` and `build/` in each project that uses them.

## Organize firmware around the hardware

- Keep pin assignments and board capabilities together, typically in `src/BoardConfig.h`. Check them against the exact board revision and the project's wiring design. Keep application settings such as sample intervals and timeouts separate.
- Use `setup()` for initialization and `loop()` for coordination. Split drivers, application logic, and UI into focused `.h` and `.cpp` files under `src/` as they grow.
- Keep calculations and state transitions independent of hardware where practical. Pass in readings and timestamps so tests can reproduce failures on a computer. See [SignalHistory](../../../Lilygo/WifiSignalMeter/src/SignalHistory.cpp).

## Keep the device responsive

- Schedule periodic work with unsigned elapsed time, e.g. `now - lastSample >= intervalMs`, so timer rollover works. Keep processing input while peripherals are busy.
- Give peripheral operations timeouts and a recovery path. Distinguish missing readings from valid zeroes. Log failures and recovery over serial without flooding the log on every loop.
- Bound growing histories and queues. Define what happens when they fill. Reuse buffers in frequently called code and check RAM and flash usage after substantial changes.

## Verify and document

- Compile affected targets after code changes. Run relevant tests and add focused regression coverage for logic such as timer rollover, buffer limits, and missing samples when warranted.
- Keep the project README short. Include the board revision, required parts, design link where applicable, exact build command, controls, and expected behavior.
- Report which targets compiled, which tests or simulations passed, and what was observed on physical hardware. If hardware checks remain, give a short check with the expected result.
