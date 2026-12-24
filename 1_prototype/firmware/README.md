# KittyBot – Firmware v0.2 (in development)

🇩🇪 [Deutsche Version](README_De.md)

> [!WARNING]
> Compiles, but **has not run on real hardware yet**. Speeds and colours are starting values.

Arduino sketch for the ESP32-S3-DevKitC-1 N16R8 with a DRV8833, two GC9A01 displays, OLED, LED stick, TTP223B, HC-SR04 and SG90. Wiring: [wiring.md](../wiring.md).

## Install and upload

Once (the board package is about 1.2 GB):

```bash
arduino-cli core update-index --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

```bash
arduino-cli core install esp32:esp32@3.3.13 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

```bash
arduino-cli lib install LovyanGFX "Adafruit NeoPixel"
```

Then compile and upload, always in one go. `upload` alone only sends the last build. Use the USB-C socket labelled **UART** or **COM**:

```bash
arduino-cli compile --upload -p /dev/cu.usbserial-XXXX kittybot
```

The board settings are in `kittybot/sketch.yaml`. In the Arduino IDE, choose **ESP32S3 Dev Module**, Flash Size **16MB**, PSRAM **OPI**, Partition Scheme **16M Flash (3MB APP/9.9MB FATFS)**.

For German output (serial and OLED), set `KITTYBOT_LANG_DE` in `config.h` to `1`.

Memory: 437 KB flash (13 %) and 27 KB RAM (8 %), with Wi-Fi 1090 KB (34 %) and 52 KB (15 %). At run time the eyes take about 115 KB more, and Wi-Fi needs some as well.

## Remote control over Wi-Fi

Steer the cat in the browser, no app needed. Set it up once:

```bash
cp kittybot/secrets.example.h kittybot/secrets.h
```

Enter your Wi-Fi (2.4 GHz) and a separate password for the web page in `secrets.h`, then upload the sketch again. Git ignores the file. Without it, Wi-Fi stays off.

Then open **http://kittybot.local**. If that doesn't work, use the IP address from the system page of the OLED or from the serial monitor.

- **Driving:** hold an arrow, on a computer also `W` `A` `S` `D` or the arrow keys. Space = stop.
- **Away from home:** if the cat can't find your Wi-Fi for 20 s, it opens its own network "KittyBot". Its password is the one of the web page, the address is http://192.168.4.1. It returns to the home network after a restart.
- **Connection lost:** without a drive command for 0.5 s the motors stop. A cat that roams by itself keeps roaming.
- **Priority:** the stop button, petting and obstacle detection come first. After Stop only "Sit", "Roam", "Sleep" or the start button wakes the cat.

> [!CAUTION]
> Do **not** open the page to the internet with port forwarding: it is not encrypted (http). To reach it safely from outside, use a VPN into your home network, for example from your router. Only drive the cat while you can see it.

## Controls

| Control | Effect |
|---|---|
| **Start** | roam. Pressed again: sit |
| **Mode**, short | temper: calm (75 %), normal (100 %), wild (130 %) |
| **Mode**, long | next OLED page: cat, sensors, system |
| **Stop** | motors off at once. Only Start, or a command, wakes the cat again |
| Stroking the head | the cat stops and purrs, then carries on |
| Hand within 10 cm of the snout for about 1 s | happy dance, then it roams |

Don't touch the head while switching on: the touch sensor calibrates itself then.

## What the cat does

| State | Eyes | Spine | Tail | What happens |
|---|---|---|---|---|
| **Waking up** | blue, opening | dim blue | still | after power-on, about 2 s |
| **Sitting** | turquoise, looks around | breathes | still, wags if something comes closer than 40 cm | waits |
| **Happy** | pink ^ ^ | pink waves | wags fast | little dance, then roams |
| **Roaming** | turquoise | running light | sways | slows down from 60 cm before an obstacle |
| **Avoiding** | orange, wide open | flashes | wags fast | under 22 cm, or when **stuck**: stop, back up, turn away |
| **Looking** | left, right, blinks | breathes | sways | short break every 15–40 s |
| **Purring** | pink ^ ^ | pink waves | wags | while being stroked and 2.5 s after |
| **Sleeping** | blue, half closed | dim blue | still | after 3 min of roaming |
| **Stopped** | turquoise | off | still | after the stop button |
| **No sensor** | orange | flashes red | still | the HC-SR04 does not answer: the cat refuses to drive |

## Serial commands

115200 baud, one character each. **The stop button ends every test.**

| Key | Effect |
|---|---|
| `1` / `0` / `n` | roam / sit / sleep |
| `w` `a` `s` `d` | drive by hand, 0.6 s each. `q` = stop |
| `+` / `-` | speed 50–150 % |
| `i` | status |
| `f0` … `f4` | eye mood: off, normal, happy, surprised, sleepy |
| `c` | all moods, 2 s each |
| `m` | **motors** one by one |
| `e` | **eyes**: test picture, gaze directions, moods |
| `u` | **ultrasonic** for 5 s |
| `t` / `z` | **tail**: one sweep / hold the centre for fitting the horn |
| `l` | **lights**: every LED and all effects |
| `b` | **buttons and petting** for 10 s |
| `o` | next **OLED** page |
| `p` | **power test**: everything at once for 10 min |
| `h` | help |

## Bench test

Do this before the CAD work starts. A breadboard is fine for signals, but connect motors and battery **directly to the DRV8833**. The wheels must turn freely.

1. **Without parts:** measure the 5 V rail and the ESP32's 3V3 pin. Check nSLEEP as described in [wiring.md](../wiring.md#on-the-main-board).
2. **ESP32 alone:** upload the sketch. The help appears in the serial monitor. "No sensor" is correct at this point.
3. **One part at a time**, switched off while plugging in: OLED (`i` shows "OLED ok"), eyes (`e`), HC-SR04 (`u`), buttons and touch sensor (`b`), LEDs (`l`), servo (`t`), motors (`m`).
4. **Pull out the HC-SR04** while the cat roams: it must stop and flash red.
5. **Power test (`p`), with Wi-Fi on and the web page open:** measure the 5 V rail meanwhile. It must stay **above 4.7 V** and the 3V3 pin at about 3.3 V. The ESP32 must not restart, and DRV8833 and battery shield must not get too hot to touch. After a voltage drop the next start prints "brown-out".
6. **Remote control:** wheels off the ground, hold an arrow and switch off the phone's Wi-Fi. The wheels must stop within about 0.5 s. Also check that the eyes stay smooth (`i` shows the pictures per second).
7. **Main switch off:** everything goes dark. Measure the current the battery shield still draws from the cell.

Write down the results, especially 5 and 7. They decide whether the battery shield stays.

## Code structure

| File | Contents |
|---|---|
| `kittybot.ino` | `setup()` and `loop()`. The loop only calls the modules, nothing blocks |
| `config.h` | all settings and pins |
| `Behavior.*` | state machine from the table above |
| `Drive.*` | motors on the DRV8833, smooth acceleration, 20 kHz PWM |
| `Eyes.*` | cyber iris on both displays, own task on core 0 |
| `Lights.*` | effects of the spine |
| `Status.*` | OLED pages, own task on core 0 |
| `Buttons.*`, `Touch.*` | debounced inputs |
| `Sonar.*` | HC-SR04 by interrupt, detects a missing sensor |
| `Tail.*` | smooth swinging, servo off at rest |
| `Web.*`, `WebPage.h` | Wi-Fi, web server (own tasks) and the web page. Commands reach the loop through a queue |
| `secrets.example.h` | template for `secrets.h` with the Wi-Fi login |
| `Console.*` | serial commands and tests |

PWM channels: motors 0–3, servo 4, backlight 6. Channels 2n and 2n+1 share a timer, so don't mix different frequencies in one pair.
