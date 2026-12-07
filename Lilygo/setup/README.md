# LILYGO T-Embed CC1101 Plus setup

## Launcher

### Unbox and connect

- **Board** — Check the model on the box. These steps are for the T-Embed CC1101 Plus. If it says **Plus V2**, check Launcher support for that revision before flashing. [LILYGO board and factory images](https://github.com/Xinyuan-LilyGO/LilyGoLib/blob/master/firmware/README.md)
- **microSD** — With the device off, insert the card into the microSD slot.
  - Recommended — microSDHC, up to 32 GB, formatted FAT32. If it’s already FAT32, use it as-is. [Launcher SD card notes](https://github.com/bmorcelli/Launcher/wiki/Functionalities-explained#sd-card-notes)
- **USB-C** — Connect the LilyGO to the PC with a data cable.

### Flash bmorcelli’s Launcher

- **Tool** — Use the project’s web flasher in desktop Chrome or Edge. It installs a prebuilt Launcher, so this step needs no IDE or compilation. [Launcher Web Flasher](https://bmorcelli.github.io/Launcher/webflasher.html)
  1. Select **Last Release → Lilygo → T-Embed All Models**.
  2. Click **Install** and select the LilyGO’s serial port in the browser prompt.
  3. Follow the prompts and keep USB connected until flashing finishes.
  4. If it stays in download mode afterward, press **RESET** with the dial released.
- **Port missing or connection fails**
  - Check the USB data cable and close any open serial monitor.
  - Hold the center of the dial (**BOOT**), tap **RESET**, then release the dial. Retry **Install**. [LILYGO download mode](https://github.com/Xinyuan-LilyGO/LilyGoLib/blob/master/docs/lilygo-t-embed-plus.md#3-entering-download-mode-on-the-t-embed-plus)
- **Factory restore** — The first flash can replace the factory firmware and settings. LilyGo Flash Lab has the matching factory image if needed. [Factory restore guide](https://github.com/Xinyuan-LilyGO/LilyGoLib/blob/master/firmware/README.md#lilygo-flash-lab)

### Boot and check the card

- **Launch** — At the Launcher splash screen, press the dial to open the menu. Turn the dial to highlight **SD**, then press it to open the card browser.
- **Card detection** — Launcher mounts a compatible card when you open **SD**. Card setup and Wi-Fi can be skipped for this check.
  - An empty browser is fine on a blank card. To test writing, create a folder called `test` in the SD browser and check that it appears.
  - If the card fails to mount, power off, reseat it, and check its format on the PC. Back up existing files before reformatting.
- **Default boot** — Enable **CFG → Boot to Launcher** to open Launcher on startup. To run other firmware later, choose it from the installed apps in Launcher. [Launcher menus](https://github.com/bmorcelli/Launcher/wiki/Functionalities-explained#cfg)
- **Storage** — Launcher lives in internal flash. The card can hold firmware `.bin` files for later. Launcher copies a selected file into internal flash to run it. [How Launcher works](https://github.com/bmorcelli/Launcher/wiki/Explaining-the-project)
- **Boot and SD check** — Launcher boots, the dial works, and **SD** opens the card browser.

### Connect Launcher to Wi-Fi

- **Connect** — On the LilyGO, open **OTA**.
  - Pick your home network name (SSID). The T-Embed CC1101 Plus uses **2.4 GHz** Wi-Fi. [LILYGO hardware reference](https://github.com/Xinyuan-LilyGO/LilyGoLib/blob/master/docs/hardware/lilygo-t-embed-plus.md#hardware-features)
  - Enter your Wi-Fi password on Launcher’s on-screen keyboard.
- **Check** — Open **OTA List** if the chooser appears. Wi-Fi setup is done once the **LauncherHub** catalog loads. [Launcher OTA menu](https://github.com/bmorcelli/Launcher/wiki/Functionalities-explained#ota)
