# LILYGO as a YubiKey

Turns the LilyGO into a USB security key, like a YubiKey. You can back the key up to a file and load it onto a new LilyGO.

**Firmware** — [LibreFido](../../ExternalFirmware/README.md#librefido). Free.

## Good to know

- **Backup** — One file, locked with a password you pick. File + password = your key.
  - Keep the file on the notebook and the password in a password manager.
- **SD card** — Not used. Losing it changes nothing.
- **Launcher gets replaced** — You can flash it back later, but that wipes the key. Back up first.
- **Theft** — Whoever holds the LilyGO could copy the key off it. Treat it like a house key.
- **Small project** — One developer, not certified. Keep recovery codes for important accounts.

## Flash

- **Download** — From the [latest release](https://github.com/Felix3322/esp32-yubikey5c/releases/latest), get:
  - `librefido-…-esp32s3-standard-full.bin` — the firmware
  - `librefido_tools-…-py3-none-any.whl` — the PC app
- **Flash** — Use Espressif's [web flasher](https://espressif.github.io/esptool-js/) in Chrome or Edge.
  1. Hold the dial center, tap **RESET**, release the dial.
  2. Click **Connect** and pick the LilyGO's port.
  3. Set the address to `0x0`, choose the `.bin` file and click **Program**.
  4. When it finishes, press **RESET**.

## Set up

- **PC app** — Install Python, then run `pip install` on the `.whl` file.
  - `librefido info` checks that the PC sees the LilyGO.
  - `librefido-gui` opens the window app.
- **PIN** — On Windows, open **Settings → Accounts → Sign-in options → Security key → Manage** and set a PIN.
- **Touch** — When something asks you to touch the key, press the dial.

## Back up

1. `librefido export lilygo.lfbk` — press the dial, enter the PIN, pick a password.
2. `librefido verify lilygo.lfbk` — checks the file.
3. Copy the file to the notebook.

Make a new backup after adding accounts. Only run backups on a PC you trust.

## Restore on a new LilyGO

1. Flash it like above.
2. Load the backup into slot 1: `librefido import lilygo.lfbk --profile 1`.
3. Enter the password and press the dial. Log in somewhere to test.
