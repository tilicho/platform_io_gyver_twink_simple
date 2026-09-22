# GyverTwink PlatformIO Project

Console PlatformIO project for the ESP8266 GyverTwink firmware.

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
