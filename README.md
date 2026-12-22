# qlockthree

Firmware for a word clock with WS2812 LEDs, for ESP32, ESP32-S2, ESP32-S3 and ESP32-C3 boards.

## Features

- **Many boards**: pick your board in one line, see [Choose your board](#1-choose-your-board)
- **WiFi setup portal**: no code changes needed, credentials are stored on the device
- **Web interface**: status, time zone, LED pattern, layout, birthdays and cloud pairing at `http://qlockthree.local/`
- **Automatic updates** from GitHub releases, plus uploads over WiFi during development

## Getting started

You need [PlatformIO](https://platformio.org/install) (VS Code extension or command line).

### 1. Choose your board

Open `platformio.ini` and set your board. This is the only line you have to change:

```ini
default_envs = esp32c3
```

| Setting | Board | LED data pin |
|---|---|---|
| `esp32c3` | ESP32-C3: DevKitC-02, DevKitM-1, "SuperMini", LOLIN C3 | GPIO 0 |
| `esp32` | Classic ESP32: DevKit, NodeMCU-32S, WROOM/WROVER, D1 mini32 | GPIO 16 (WROVER: change it, e.g. to 4) |
| `esp32s2` | ESP32-S2: Saola, LOLIN S2 mini | GPIO 4 |
| `esp32s3` | ESP32-S3: DevKitC-1, DevKitM-1 | GPIO 16 |
| `feather-esp32` | Adafruit HUZZAH32 / ESP32 Feather | GPIO 27 |
| `feather-esp32v2` | Adafruit ESP32 Feather V2 | GPIO 27 |
| `feather-esp32s2` | Adafruit Feather ESP32-S2 | GPIO 5 |
| `feather-esp32s3` | Adafruit Feather ESP32-S3 | GPIO 5 |
| `xiao-esp32c3` | Seeed Studio XIAO ESP32C3 | GPIO 10 (D10) |
| `xiao-esp32s3` | Seeed Studio XIAO ESP32S3 | GPIO 9 (D10) |

Connect the data wire of the LED strip to that pin. If yours is on another pin, change `LED_DATA_PIN` of your board in `boards.ini`.

Your board is not listed? If it has one of the four chips above, first try the entry with the same chip. To add it properly, see [Adding a board](#adding-a-board). ESP8266 boards and boards without WiFi are not supported.

### 2. Upload

Connect the board over USB, then:

```bash
pio run --target upload
```

```bash
pio device monitor
```

The monitor shows the board name, the LED pin and the IP address at startup.

### 3. Connect to WiFi

1. The device opens a WiFi network named `qlockthree` (no password). Connect to it.
2. The setup page opens on its own. If not, go to `http://192.168.4.1`.
3. Select your WiFi network and enter its password. Only 2.4 GHz networks work.

The clock is now at `http://qlockthree.local/`. Choose the layout of your clock under LED mapping.

To switch to another network later, click "Reset WiFi" in the web interface. The setup portal also opens when the saved network can't be reached.

Instead of using the portal, you can set `WIFI_SSID` and `WIFI_PASSWORD` in `include/config.h`. That file is part of the repository, so don't commit your password.

### Flash a release without building it

Download `qlockthree-usb-images-X.X.X.zip` from the [latest release](https://github.com/craftycram/qlockthree/releases/latest), unpack it and flash the file of your board. This also erases saved settings.

```bash
esptool.py write_flash 0x0 qlockthree-esp32c3-X.X.X-complete.bin
```

## Updates

**Automatic:** the clock looks for a new GitHub release after startup and then every hour, and **installs it without asking**. It only takes the file built for its own board, `qlockthree-<board>-<version>.bin`. During development, keep `CURRENT_VERSION` in `include/config.h` at least as high as the latest release, otherwise the release replaces your build.

**Over WiFi**, while developing:

```bash
pio run --target upload --upload-port qlockthree.local
```

Anyone in your network can do this. To protect it, set `OTA_PASSWORD` in `include/config.h`, pass it to `otaManager.begin()` in `src/main.cpp`, and add `--auth=<password>` to `upload_flags`.

## Adding a board

Copy a block in `boards.ini`, rename it, and set the PlatformIO board id and the LED pin:

```ini
[env:my-board]
board = esp32dev
board_build.partitions = min_spiffs.csv
build_flags =
  ${env.build_flags}
  -D LED_DATA_PIN=4
```

Builds and releases pick it up on their own. The comments at the top of `boards.ini` list what to watch out for, including which names are not allowed. New LED layouts are described in `mappings/README.md`.

## Troubleshooting

### LEDs Stay Dark or Show Random Colors
- Compare the LED pin printed at startup with your wiring
- Connect the ground of the LED power supply to the ground of the board
- Some strips need a level shifter, because the boards send 3.3 V instead of 5 V

### WiFi Connection Issues
- Verify SSID and password are correct
- Check that your WiFi network uses 2.4GHz (ESP32 doesn't support 5GHz)
- Ensure the device is within WiFi range

### OTA Update Issues
- Make sure the device is connected to WiFi
- Verify the hostname/IP address is correct
- Check that no firewall is blocking the connection
- "The firmware does not fit into the app partition" during the build: choose a partition table with two larger app slots, see `board_build.partitions` in `boards.ini`. Clocks already in use keep their old table until they are flashed over USB

### Can't Find Device on Network
- Check your router's connected devices list
- Use network scanner tools to find the IP address
- Try accessing via IP address instead of hostname

## Builds and releases

`scripts/build.sh help` lists shortcuts for the common commands. `scripts/build.sh release` builds all boards and puts the release files in `release/`.

- **Build** (`.github/workflows/build.yml`) builds all boards on every push to `main` and on pull requests. The files are attached to the workflow run.
- **Create Release** (`.github/workflows/release.yml`) publishes a version: GitHub → Actions → "Create Release" → "Run workflow" and enter a version number such as `1.2.0`. It updates `CURRENT_VERSION`, builds all boards, tags the commit and creates the release. **Every clock online installs it within the hour**, unless it is marked as a pre-release.

A release contains:

- `qlockthree-<board>-X.X.X.bin`: firmware for updates, one per board
- `qlockthree-usb-images-X.X.X.zip`: complete images with bootloader, for new boards
