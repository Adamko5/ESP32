\# LILYGO T-Embed CC1101 — Setup \& Project Ideas

SEE ALSO THE FOLDER(S) NEXT TO THIS FILE 

\## Setup Before Starting



Before flashing random projects, two small things will save you a lot of frustration: getting the right microSD card and installing \*\*M5Launcher\*\*.



\### 1. Getting the Right microSD Card (and Why the Board Is Picky)



The T-Embed CC1101 is famously picky about microSD cards. Here is why, in plain English:



\* \*\*Format limits (FAT32 vs. exFAT):\*\* Most ESP32 firmwares can only read cards formatted as \*\*FAT32\*\*. Cards larger than 32GB (called SDXC cards) come formatted as \*\*exFAT\*\* by default, which the T-Embed usually won't recognize out of the box. Cards \*\*32GB or smaller\*\* (SDHC) natively use FAT32.

\* \*\*Older connection style (SPI mode):\*\* Your phone or laptop talks to SD cards using a fast, modern connection. A tiny microcontroller like the T-Embed uses a simpler, older mode called \*\*SPI\*\*—and it shares those data wires with other parts of the board (like the screen and the CC1101 radio). Many off-brand, ultra-cheap, or massive modern cards drop support for clean SPI timing, so the T-Embed simply pretends no card is inserted.



\*\*What to buy:\*\*

\* Pick up a name-brand \*\*16GB or 32GB SanDisk microSDHC\*\* card (they usually cost just a few euros). You don't need an expensive "Ultra Pro" speed rating—basic genuine SanDisk cards work best.

\* Format it as \*\*FAT32\*\* (if it isn't already).



\### 2. Install M5Launcher First



Normally, every time you want to try a different program on an ESP32, you have to plug it into your laptop and overwrite whatever was on it before.



\*\*M5Launcher\*\* (`bmorcelli/Launcher`) fixes this by acting like a game-cartridge menu on your T-Embed. You flash M5Launcher once, and after that you can drop multiple firmware `.bin` files onto your microSD card and switch between them anywhere using the scroll wheel:



\* \*\*Bruce\*\* — the most popular all-in-one multitool firmware for the T-Embed (IR, NFC, Sub-GHz, Wi-Fi, BLE).

\* \*\*CapibaraZero\*\* or \*\*ESP32 Bit Pirate\*\* — alternative radio/security multitools.

\* \*\*Your own custom projects\*\* — like the voice-activated remote or Wi-Fi person detector below.



> \*\*Quick hardware check:\*\* Before downloading any firmware, double-check whether your board is the standard \*\*T-Embed CC1101\*\* or the \*\*T-Embed CC1101 Plus\*\* (the Plus adds an extra nRF24 radio chip), and pick the matching build.


\### 3. Check out ```https://espterminator.com/```


\---



\# IDEAS



\## 1. Secret Keyword Voice Remote (Microphone + IR) — \*First Project!\*



Leave the T-Embed sitting on a table plugged into USB-C power, quietly listening 100% offline (no Wi-Fi or cloud needed). Whenever someone says a ridiculous custom trigger phrase—like \*\*"jacket remote destruction"\*\*—the T-Embed catches it and blasts the \*\*Volume Up\*\* infrared signal at your projector (either once or in a rapid burst of 5–10 presses so the jump is hilarious and obvious).



\### How it works

1\. \*\*Clone the projector remote:\*\* Point the real projector remote at the T-Embed's IR receiver and capture the exact "Volume Up" code (using the `IRremoteESP8266` library or Bruce firmware).

2\. \*\*Offline keyword detection:\*\* The ESP32-S3 continuously listens via its built-in microphone and runs a lightweight on-device speech detector. Three main ways to build this:

&#x20;  \* \*\*Edge Impulse (easiest start):\*\* Record \~40–50 clips of yourself saying the phrase + room noise in a free web tool, train a tiny neural net, and export it straight into an Arduino sketch.

&#x20;  \* \*\*ESP-SR MultiNet:\*\* Espressif's built-in offline speech engine—lets you type custom English phrases directly in code without training a model, though it takes a bit more setup (ESP-IDF).

&#x20;  \* \*\*microWakeWord:\*\* Uses synthetic voices to train a small model so \*anyone\* in the room can trigger the phrase, not just your voice.

3\. \*\*Fire the IR command:\*\* Once the phrase is detected, the T-Embed flashes its built-in IR LED toward the projector (and can optionally keep the screen off for stealth mode, or briefly blink the RGB ring green).



\### Good to check first

\* \*\*Verify your remote is IR:\*\* Point your projector remote at your phone camera and press Volume Up. If you see a faint purple/white flash from the tip, it's infrared. (If it's a Bluetooth-only remote, the T-Embed can instead pair as a Bluetooth media remote and send Volume Up that way.)

\* \*\*Line of sight:\*\* Keep the T-Embed's IR window angled toward the projector or bounce it off the projection screen.

\* \*\*Window length:\*\* For a 3-word phrase, set the listening window to \~2–2.5 seconds so the full phrase fits cleanly.



\---



\## 2. Wi-Fi Wave Person Detector (Wi-Fi CSI)



A motion detector that uses ordinary Wi-Fi waves already bouncing around your room—no camera or motion sensor needed.



\### How it works

\* Most devices only check basic Wi-Fi signal strength (\*\*RSSI\*\*), which is too rough to notice someone walking by.

\* The ESP32-S3 can read \*\*CSI (Channel State Information)\*\*—the detailed amplitude and phase across dozens of individual Wi-Fi subcarriers.

\* Human bodies absorb and scatter radio waves. When someone walks through the room (even behind drywall), those subtle wave patterns spike and ripple.

\* Using open-source projects like \*\*ESPectre\*\* or \*\*WiFi-Sense\*\*, you can plot a live wave/motion graph on the T-Embed's screen and make the RGB ring pulse red whenever someone crosses your "invisible tripwire."



\---



\## Sub-GHz Radio Ideas (CC1101)



The CC1101 chip lets you tune into low-power radio frequencies (commonly 433 MHz and 868 MHz in Europe) used by everyday wireless gadgets.



\### 3. Local Wireless Sensor Sniffer

Listen in on unencrypted radio broadcasts around your home and neighborhood and display live data right on the T-Embed screen. Things you can pick up include:

\* Wireless outdoor thermometers and home weather stations

\* Wireless doorbell chimes

\* Car tire pressure sensors (TPMS) broadcasting pressure and temperature



\### 4. Pocket RF Spectrum Visualizer

Turn the T-Embed into a mini radio scanner. Spin the rotary dial to sweep across 300–928 MHz and watch a live signal-strength bar graph or waterfall chart. Great for seeing what frequencies are active around you or hunting down mysterious radio interference at home.



\### 5. Universal Desk RF Controller

Many cheap wireless power outlets, LED strips, garage/gate remotes (older fixed-code ones), and motorized blinds run on simple 433 MHz signals. You can record those signals once, save them to the SD card, and use the scroll wheel to turn lights or outlets on and off from one device.



\### 6. Off-Grid Text Pager / Walkie-Talkie

If you ever grab a second CC1101 board (or a friend gets one), you can build a tiny license-free encrypted text messenger that sends short messages directly from device to device—no Wi-Fi, SIM card, or cell towers required.



\---



\## NFC \& Infrared Ideas (PN532 + IR)



\### 7. Physical Smart-Home / Spotify Jukebox

Buy a pack of cheap NFC stickers (NTAG215) or reuse old plastic cards. When you tap a card against the T-Embed, it fires a Wi-Fi webhook to trigger automations—for example, tapping a "Movie Night" card dims your smart lights, or tapping a printed mini album cover starts that exact Spotify playlist via Home Assistant.



\### 8. NFC Card Inspector \& Cloner Lab

A hands-on way to learn how contactless cards actually work. Scan unencrypted tags, old hotel keycards, arcade cards, or Amiibo backups to inspect their unique IDs (UIDs), memory sectors, and data structure—and emulate or back up basic tags directly from the T-Embed.



\### 9. All-in-One Room IR Blaster

Clone every infrared remote in your living room—TV, projector, AC unit, fan, soundbar—onto the microSD card. Instead of hunting for four remotes on the couch, just scroll through a menu with the dial and click to control everything.



\---



\## Wi-Fi, Bluetooth \& Creative Cyberdeck Builds



\### 10. AirTag \& BLE Tracker Detector

A passive Bluetooth scanner that watches nearby wireless trackers (Apple AirTags, Tiles, Samsung SmartTags) and measures how close they are.

\* \*\*Why is this useful?\*\* Two main reasons:

&#x20; 1. \*\*Anti-stalking / privacy check:\*\* If someone secretly slipped an AirTag into your backpack, coat, bike, or car, this notices a tracker persistently following you for several minutes and alerts you—especially handy if you don't carry an iPhone or want a dedicated offline check.

&#x20; 2. \*\*"Hot-or-cold" item finder:\*\* If you lose your own tracker (or keys with a Tile attached) somewhere in your house, the screen acts like a signal-strength radar that gets stronger as you walk closer to it.



\### 11. Tactile USB / Bluetooth Macro Deck

The actually-useful version of USB keyboard emulation. Plug the T-Embed into your computer (or connect over Bluetooth) so your PC sees it as a keyboard. Spin the rotary knob to choose custom shortcuts—like muting your mic, launching a dev environment, pasting boilerplate commands, or snapping windows—and click the knob to trigger them.



\### 12. Pocket Chiptune Synth / Audio Visualizer

People often forget the T-Embed has a built-in speaker, microphone, rotary encoder, and glowing RGB LED ring. You can turn it into a tiny retro synthesizer, a pocket drum machine you dial in with the wheel, or a desk ornament that makes the LED ring and screen pulse in sync with music playing in your room.



\### 13. Wardriving / Wi-Fi Coverage Mapper

Plug a tiny external GPS module into the T-Embed's expansion port (Grove/Qwiic) and go for a walk or bike ride. The board logs every Wi-Fi network it sees along with GPS coordinates and signal strength onto your SD card as a CSV file—which you can later drop onto a map to see signal dead zones or open networks around your area.

