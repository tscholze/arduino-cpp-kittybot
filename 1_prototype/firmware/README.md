# KittyBot – Firmware v0.2 (in development)

🇩🇪 [Deutsche Version](README_De.md)

> [!NOTE]
> Starting point for v0.2: so far identical to the [v0.1 firmware](../../0_prototype/firmware/README.md) except for the version number. Planned changes are in the [v0.2 plan](../README.md).

Arduino sketch for the ELEGOO UNO R3 with the L293D motor shield. The pins are assigned as in the [v0.1 wiring](../../0_prototype/wiring.md). The serial output and the code comments are in English.

## Uploading

1. Install via the Arduino IDE library manager:
   - **Adafruit Motor Shield library**. This means version 1 with `AFMotor.h`, not "Adafruit Motor Shield V2".
   - **Adafruit NeoPixel**
   - **Servo** usually comes with the IDE.
2. Open `kittybot/kittybot.ino`. Select **Arduino Uno** as the board and the matching port.
3. Upload the sketch. Connect the UNO directly to your computer via USB for this.

Alternatively with `arduino-cli` (adjust the port):

```bash
arduino-cli lib install "Adafruit Motor Shield library" "Adafruit NeoPixel" "Servo"
```

```bash
arduino-cli compile --fqbn arduino:avr:uno kittybot
```

Always compile and upload in one go. `upload` alone only sends the last build:

```bash
arduino-cli compile --upload --fqbn arduino:avr:uno -p /dev/cu.usbserial-XXXX kittybot
```

The version (`KITTYBOT_VERSION`, currently 0.2-dev) is in `config.h` and is printed when the board starts.

The serial output is in English by default. For German output, set `KITTYBOT_LANG_DE` in `config.h` to `1` and upload again. Only one language is compiled in, so this costs no memory.

Memory use: 19.4 KB flash (61 %), 646 bytes RAM (31 %).

## What the cat does

| State | Eyes | Tail | What happens |
|---|---|---|---|
| **Waking up** | blue, slowly opening | still | after switching on, about 2 s |
| **Sitting** | green, blinking, looking around | still | waits. If something comes closer than 40 cm, it looks at it and wags |
| **Happy** | pink ^ ^ | wags fast | hold your hand closer than 10 cm in front of the snout for about 1 s, and it does a little dance |
| **Roaming** | green, glint wanders | swings leisurely | drives straight ahead and slows down from 60 cm before an obstacle |
| **Avoiding** | briefly orange-red | wags fast | below 22 cm: stop, back up, turn away until clear. It turns longer in corners |
| **Looking around** | looks left, right, blinks | swings | a short pause every 15–40 s |
| **Sleeping** | blue, half closed, "breathing" | still | after 3 min of roaming, to save battery. A hand in front of the snout wakes it |

After switching on, it stays seated at first. That way it doesn't drive off the table while the USB cable is still connected to the computer. If it should start driving right away, set `AUTO_START` in `config.h` to `true`.

## Serial monitor commands

115200 baud. Each command is one character; pressing Enter afterwards doesn't matter.

| Key | Effect |
|---|---|
| `1` / `0` / `n` | roam / sit / sleep |
| `w` `a` `s` `d` | drive manually, 0.6 s each. `q` = stop. Forward still stops in front of obstacles |
| `+` / `-` | speed 50–150 % |
| `i` | status: state, distance, speed, motor values |
| `f0` … `f4` | 😺 set the eye mood: `f0` off, `f1` normal, `f2` happy, `f3` surprised, `f4` sleepy. `f` alone lists them. The mood stays until the cat changes state |
| `c` | 😺 cycle through all moods, 2 s each, then back to normal |
| `m` | **motor test**: each wheel forwards and backwards on its own. Lift the cat up first! |
| `e` | **eye test**: LED order, gaze directions, moods |
| `u` | **ultrasonic**: raw values for 5 s |
| `t` | **tail**: sweep the full range once |
| `z` | hold the servo at centre, for fitting the tail. `0` releases it again |
| `h` | help |

## First start-up

Go in this order and read the output in the serial monitor each time:

1. **`u`:** Hold your hand in front of the snout. The values should follow cleanly. If they jump wildly, that is often a TRIG/ECHO mix-up or motor noise (see noise suppression in the wiring guide).
2. **`e`:** Check where LED 0 (red) is and which way the order runs. Enter both in `EYE_LED0_ANGLE` and `EYE_CLOCKWISE`, otherwise the cat looks in the wrong direction.
3. **`m`:** The cat has to be lifted up for this. If a wheel turns the wrong way, set `MOTOR_INVERT_LEFT` or `MOTOR_INVERT_RIGHT` to `true`. Swapping the wires works just as well.
4. **`z`:** Push the tail on so that it points straight back. Then check the swing with `t`. If it hits something, reduce `TAIL_SWING`.
5. **`1`:** Let it drive on the floor. If it pulls to one side, compensate with `MOTOR_TRIM_LEFT` and `MOTOR_TRIM_RIGHT`.

## Customising

Everything important is commented in [`kittybot/config.h`](kittybot/config.h):

- Speed, acceleration and start-up threshold of the motors
- Distances for braking, avoiding and the hand
- Pause and sleep times
- Eye colours and brightness
- Centre position and swing of the tail

If only the servo dummy is fitted, you can set `TAIL_ENABLED = false`. It isn't necessary, though.

## Code structure

| File | Contents |
|---|---|
| `kittybot.ino` | `setup()` and `loop()`. The loop only calls the modules; nothing blocks |
| `config.h` | all settings |
| `Behavior.*` | state machine from the table above |
| `Drive.*` | motors with smooth acceleration, trim and direction reversal |
| `Eyes.*` | iris, glint in the gaze direction, eyelids for blinking, happy and tired |
| `Sonar.*` | HC-SR04 every 60 ms, with the median of 3 readings against outliers |
| `Tail.*` | smooth swinging. At rest the servo is switched off so it doesn't hum |
| `Console.*` | serial commands and tests |

No timer conflict: the motors on M3/M4 use the PWM outputs of Timer 0, whose clock `millis()` also runs on (the motor library leaves it unchanged). The servo uses Timer 1. Timer 2 stays free, so `tone()` works too. To switch back to M1/M2, set `MOTOR_LEFT_PORT`/`MOTOR_RIGHT_PORT` in `config.h`. The eyes only send data when something changes. That keeps the servo twitching that NeoPixel otherwise causes to a minimum.
