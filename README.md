# GyverTwink PlatformIO Project

This project is a simplified, standalone version of [AlexGyver's original GyverTwink project](https://github.com/AlexGyver/GyverTwink), adapted for building and uploading with PlatformIO on an ESP8266.

It keeps the LED effects, automatic effect switching, and local button controls, while disabling the original Wi-Fi setup portal, access-point/client connection setup, UDP/app control, interactive LED calibration, and automatic power-off timer. Some of the original networking and calibration code remains commented out in the source.

The current configuration uses a 50-LED WS2812 strip on `D1` with RGB color order and a touch button on `D0`. LED coordinates are initialized as a straight strip. A single click toggles power, a double click selects the next effect, and holding the button adjusts brightness; each release after an adjustment reverses the adjustment direction.

## Setup on macOS

```sh
./init.sh
```

The script uses an existing PlatformIO installation or installs it through [Homebrew](https://brew.sh), then installs the dependencies defined in `platformio.ini`. Install Homebrew first if neither tool is available.

## Build and upload

Build:

```sh
pio run
```

Upload:

```sh
pio run -t upload
```

Serial monitor:

```sh
pio device monitor
```

The default board is `d1_mini`. Change `board` in `platformio.ini` if your ESP8266 board is different.
