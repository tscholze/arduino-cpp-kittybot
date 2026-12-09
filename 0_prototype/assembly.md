# KittyBot v0.1 – Build Guide 🐱

🇩🇪 [Deutsche Version](assembly_De.md)

![KittyBot finished](images/14_finished.png)

This guide takes you through 13 steps from printing to the finished robot. First you build the **lower chassis** (base plate with motors and battery), then the **upper assembly** (deck with UNO, head and body shell). Finally you join the two.

> **Why this order?** Some screws can no longer be reached later. The skid is screwed on underneath the battery holder, and the body shell is screwed on through the deck from below. So stick to the order.

**Colours in the images:** yellow blocks = TT motors, green = battery shield, blue = UNO with L293D shield. **Red** marks screws and nuts: the line with the arrowhead shows which hole the screw goes through and which heat-set insert or nut it ends in. These are simplified placeholders. The real components look different but have the same size.

---

## What you need

**Tools**
- Soldering iron with an M3 heat-set tip (or a regular tip at about 220 °C)
- 2 mm hex key (for M3 button heads ISO 7380), plus a 2 mm **L-shaped key** for tight spots
- Small Phillips screwdriver (M2 screws on the servo)
- Side cutters, wire stripper, solder, heat-shrink tubing
- Optional: superglue for nose and ears

**Parts to buy** (full list in the [README](README.md#3-parts-to-buy))

| Part                                                  | Qty     |
| ----------------------------------------------------- | ------- |
| M3 heat-set inserts (for a Ø 4.0 hole)                | 50      |
| M3 × 8 button head                                    | 42      |
| M3 × 6 button head (UNO + plastic washer, battery shield) | 8   |
| M3 × 25 button head + M3 nut (motors)                 | 4 each  |
| M3 × 10 + M3 nut (tail mount)                         | 2 each  |
| M2 screws: 2× for the servo, 1× M2 × 10 for the tail  | 3       |
| 2-pin connectors, e.g. JST-XH or Dupont               | 3 pairs |
| 330 Ω, 470 µF / 10 V, USB-A → B cable about 30 cm (optional: 2× 100 nF) | 1 each  |

---

## Step 1 – Print the parts

Print the **fit test first** (`fit_test.stl`, about 20 min) and use it to check your actual components. Details are in the [README](README.md#1-fit-test-first-about-20-min).

Then open `kittybot_plates.3mf` in Bambu Studio. The parts are already spread over 8 plates, one colour per plate. Settings: PLA, 0.2 mm, 3 walls, 15 % gyroid, no supports. About 9.4 h and 306 g in total.

|                             Gray 1                              |                              Gray 2                               |                 Gray 3                 |                Orange 1                |
| :-------------------------------------------------------------: | :---------------------------------------------------------------: | :------------------------------------: | :------------------------------------: |
|                ![Gray 1](images/01_plate_1.png)                 |                 ![Gray 2](images/01_plate_2.png)                  |    ![Gray 3](images/01_plate_3.png)    |   ![Orange 1](images/01_plate_4.png)   |
| Base plate, battery holder, motor mount L, tail mount, 4 pillars | Deck, motor mount R, neck, 2 ring clamps, HC clamp, servo dummy |                  Skid                  |       Body shell, 2 ears, tail         |
|                          **Orange 2**                           |                           **Orange 3**                            |               **White**                |                **Pink**                |
|               ![Orange 2](images/01_plate_5.png)                |                ![Orange 3](images/01_plate_6.png)                 |    ![White](images/01_plate_7.png)     |     ![Pink](images/01_plate_8.png)     |
|                              Head                               |                          Head back cover                          |    2 eye lenses, 2 whiskers, paws     |                  Nose                  |

---

## Step 2 – Set the heat-set inserts

Set all 50 heat-set inserts **before** assembly. Place the insert on the Ø 4 hole and let it sink in straight and without pressure using the soldering iron (about 220 °C) until it is flush. Let it cool briefly.

| Part                       | Inserts | Where                                                                       |
| -------------------------- | ------- | --------------------------------------------------------------------------- |
| Motor mount left / right   | 2 each  | in the foot (bottom). The motor screws use regular nuts (step 3)            |
| Skid                       | 2       | top of the flange                                                           |
| Paws                       | 4       | top of the flange                                                           |
| Battery holder             | 2 + 4   | 2 in the front ears (bottom), 4 in the risers for the battery shield (top)  |
| Pillars                    | 2 each  | top and bottom                                                              |
| Deck                       | 4       | UNO risers                                                                  |
| Neck                       | 6       | 2 at the bottom (deck), 4 at the top (head)                                 |
| Head                       | 12      | 4 eye bosses, 2 HC bosses, 2 whisker bosses, 4 corner posts (back cover)    |
| Body shell                 | 4       | in the 4 body posts (bottom)                                                |

> **Tip:** The inserts in the head and in the body shell sit deep. Use a long, slim tip and turn the part so that the hole faces up.

---

## Step 3 – Motors onto the motor mounts

![Motors onto the motor mounts](images/02_motors.png)

> **Cables in the pictures:** violet = motor wires, red/black = 5 V/GND from the battery, cyan = head bundle (rings + HC-SR04), pink = servo, dark grey = USB cable, white blocks = connector halves. The routes are drawn schematically; the pins on your shields may sit a little differently.

1. First solder the wires (about 20 cm) to the motor terminals. You won't reach them easily later. The wires leave the motor at its rear end (violet in the picture). Optionally add a 100 nF capacitor across each motor's terminals (see [noise suppression](wiring.md#notes)). If you don't have one, leave it out.
2. Press one **M3 nut** into each of the two hex pockets on the inside of the mount.
3. Place each motor on the **outside** of its motor mount. The gearbox with the shaft is at the front, the motor points backwards. The inner shaft passes through the Ø 8 hole in the mount.
4. The white retaining clip at the motor end sits in the cutout at the rear end of the mount. The motor must lie flat against the mount.
5. Screw each motor on with **2× M3 × 25** from the outside, through motor and mount into the nuts.

![Motor mount in print orientation: cutout for the motor clip on the left, nut pockets on top](images/02_motor_mount_print.png)

> An M3 × 25 is long enough: 18.8 mm motor plus 4 mm mount. The nut sits recessed in its pocket, and the screw sticks out about 2 mm on the inside.

---

## Step 4 – Motor mounts onto the base plate

![Motor mounts onto the base plate](images/03_motor_mounts.png)

Place both motor mounts on the base plate and screw them **from below** with **2× M3 × 8** each through the grid into the inserts in the feet. The mounts sit in the middle and the shafts line up.

Watch the rows of holes: the **front** foot screws go through the **3rd row of holes from the front**, the **rear** ones through the **7th row**.

---

## Step 5 – Skid and paws under the base plate

![Skid and paws under the base plate](images/04_skid.png)

1. Hold the **skid** under the rear of the base plate with the dome facing down.
2. Screw it on **from above** with **2× M3 × 8**.
3. Hold the **paws** under the front of the base plate and screw them on **from above** with **4× M3 × 8**.

> **Important:** The skid must go on **before** the battery holder, because its screws end up under the battery holder's floor. Use button-head screws (ISO 7380): their heads sit in the two Ø 7 holes in the holder's floor, so the holder lies flat on the base plate and the heads stay below the battery shield. Cylinder-head screws (DIN 912) are too tall here.

The skid is fully printed and slides on smooth floors. Smooth the dome with fine sandpaper and it glides better. On carpet it drags more than a ball would.

> **Later with a steel ball:** `kittybot.sc` still contains the ball caster for a Ø 12.7 mm steel ball (`stl/03_ball_caster.stl`). It has the same screw holes and is easy to swap in.

---

## Step 6 – Battery holder and battery

![Battery holder and battery](images/05_battery.png)

1. Place the **battery holder** on the rear of the base plate and screw it **from below** with **2× M3 × 8** into the two front ears. It has no ears at the back. There it is held later by the two rear pillars, which pass through its round cutouts.
2. Put the 18650 cell into the battery shield, lay the shield on the four risers in the holder and screw it down with **4× M3 × 6**. **The long side with micro-USB and switch faces backwards.** The holder has no side walls, so micro-USB, switch and USB-A stay freely accessible.
3. Solder or plug one pair of wires onto the battery shield's **5V/GND** pins for the motor supply (EXT_PWR). It gets a **connector half** at the end, see step 12. The eyes get their power from the UNO, not from here.
4. **Lay the cables** (see picture): the battery pair (red/black) goes straight up on the left side (+Y) and ends below the rear left slot of the deck. The motor wires (violet) run from the rear motor ends up between motor and battery holder, then forward over the motors to the middle. Their connector halves end there, below the slot in front of the UNO. Leave all three loose; the deck comes on top later.

> **Check before printing:** The riser positions are estimated (93 × 23 mm centre to centre, 3 mm in from each edge of a 99 × 29 mm board). Measure the holes on your shield. If they differ, change `sh_dy` and `sh_dx` in `kittybot.sc` and re-export the battery holder.

The **lower chassis is done**. Set it aside.

---

## Step 7 – Deck: pillars, UNO and neck

![Deck with pillars, UNO and neck](images/06_deck.png)

The deck is the base of the upper assembly. The order matters here because the neck later covers two of the pillar screws.

1. **Pillars:** Screw the 4 pillars under the deck **from above** with **4× M3 × 8**: two at the front (where the neck will sit), two at the rear near the centre. The screws go through the deck into the upper inserts of the pillars.
2. **UNO:** Place the UNO with plastic washers on the four bosses and screw it down with **4× M3 × 6**. The **USB-B socket faces right**. Plug on the L293D shield and **remove the PWR jumper**.
3. **Neck:** Place the neck on the front of the deck and screw it on **from below** with **2× M3 × 8**.

Now the pillars are underneath and you can stand the deck on them.

---

## Step 8 – Fit out the head

### Inside: eyes and ultrasonic sensor

![Head from the inside](images/07_head_inside.png)

1. **Eyes:** Insert one white **eye lens** into each eye hole from the inside. The flange rests on the inside.
2. Solder the wires to the NeoPixel rings. The left ring gets DIN, 5V and GND, plus DOUT → DIN to the right ring. The **470 µF capacitor** goes across 5V/GND of the left ring.
3. Place a ring on each lens with the LEDs facing forward. The **ring clamp** goes on top, with the wire running through the notch. **2× M3 × 8** each into the eye bosses.
4. **HC-SR04:** Place the sensor on the four pads with the transducers facing forward; the transducers poke through the holes. The **HC clamp** goes on top, with the pin header sticking out through the window. **2× M3 × 8**.
5. Route all wires (rings: 5V, GND, DIN; HC-SR04: VCC, TRIG, ECHO, GND) to the cable hole at the bottom of the head. Leave them about 25 cm long. In the picture the bundle is cyan: ring wires along the inside down to the hole, HC-SR04 wires straight back, and the short DOUT → DIN jumper between the rings at the top.

### Outside: nose and whiskers

![Head from the front](images/08_head_front.png)

6. **Nose:** Push the tab into the small square hole above the sensor. If it is loose, use a drop of superglue.
7. **Whiskers:** Screw one whisker into each boss next to the sensor from the front with **1× M3 × 8**.

---

## Step 9 – Head onto the neck, back cover and ears

![Head onto the neck](images/09_head_mount.png)

1. Thread the head wires down through the channel in the neck and the slot in the deck (cyan). Under the deck the bundle later runs back to the slot just in front of the UNO and comes up there to the pin headers (step 11).
2. Place the head on the neck and screw it **from the inside** with **4× M3 × 8** through the head's floor into the upper neck inserts. The head is still open at the back, so you can reach in easily.
3. Fit the **back cover** into the head from behind and screw it into the corner posts with **4× M3 × 8**.
4. Push the **ears** from above through the slots in the head into the pockets of the back cover. If they wobble, a drop of glue helps.

> The back cover has to go in **now**. Once the body shell is in place, there is no room behind the head.

---

## Step 10 – Tail mount onto the body shell

![Tail mount, servo and tail](images/10_tail.png)

1. Place the **tail mount** on the top rear of the body shell. Screw it on from above with **2× M3 × 10**; the **nuts** go on the inside.
2. Put the **servo dummy** or a real **SG90** into the pocket and fasten it with **2× M2**. The servo cable comes out on the right-hand end (in driving direction). It goes down through the notch at the bottom of the pocket and then through the wide hole into the body shell.
3. Fit the **tail**:
   - Take the **single-arm horn** from the SG90's accessory bag. Do not push the tail straight onto the white servo shaft; it only fits onto the horn.
   - Push the horn onto the servo shaft. Leave out the small horn screw for now.
   - Set the tail on top so that the horn sits in the pocket on the tail's underside: the round hub in the round recess, the arm in the channel.
   - Screw it down from above with **1× M2 × 10**. The screw goes through the hole in the tail and the horn into the servo shaft.

   ![Underside of the tail with the horn pocket](images/10_tail_horn.png)

> With a real SG90, only fit the tail in step 13. There the firmware centres the servo (command `z`).

---

## Step 11 – Wiring and body shell

![Body shell onto the deck](images/11_body_shell.png)

![Cable routes on the deck (body shell and head hidden)](images/11_wiring.png)

**Cable routes on the deck:**

- **Head bundle (cyan):** from the neck down through the slot under the neck, under the deck backwards, and up again through the slot in front of the UNO to A0–A2 and 5V/GND on the UNO's front edge.
- **M3/M4 (violet):** from the terminal on the left edge of the shield down beside the UNO, along the deck to the slot in front of the UNO, and through it downwards. The connector halves hang below the deck.
- **EXT_PWR (red/black):** from the terminal at the front right corner, along the front of the UNO to the rear left slot (above the battery), and through it downwards.
- **Servo (pink):** from the hole in the top of the body shell straight down to SER1.

The deck stands on its pillars on the table. The lower chassis is not attached yet.

1. **Head wires** to the UNO or the shield, see the [wiring diagram](wiring.md):
   - Ring DIN → **A0** through the **330 Ω resistor**
   - HC-SR04 TRIG → **A1**, ECHO → **A2**, VCC → **5V**, GND → **GND**
   - Ring 5V → **5V**, ring GND → **GND** on the UNO / motor shield, right next to the sensor
2. **Servo** to the **SER1** header.
3. **Prepare the connections to the lower chassis:** Connect a short wire (about 10 cm) with a connector half to each of **M3**, **M4** and **EXT_PWR**. Route them down through the slots in the deck.
4. Place the **body shell** on the deck from above. It has to fit behind the head.
5. Screw it **from below** with **4× M3 × 8** through the deck into the body posts. There are only 30 mm of space under the deck, so use the **L-shaped key**.

The **upper assembly is done**.

---

## Step 12 – Upper assembly onto the lower chassis

![Upper assembly onto the lower chassis](images/12_joining.png)

1. Hold the upper assembly over the lower chassis and plug the three connectors together:
   - Left motor ↔ M3
   - Right motor ↔ M4
   - Battery 5V/GND ↔ EXT_PWR
   The pairs line up vertically: the two motor connectors below the slot in front of the UNO, the battery connector below the rear left slot.
2. Set the upper assembly down. The pillars stand on the base plate; no wires may be pinched. Push the plugged connectors into the space above the motors.
3. Lay the robot on its side and screw the 4 pillars on **from below** with **4× M3 × 8** through the base plate.
4. Plug the **USB cable** from the battery shield's USB-A socket into the UNO's USB-B socket. You can reach it through the window on the right of the body shell. If the USB-A socket is on the left side, run the cable around the back of the robot. About 30 cm is enough for that. The step 13 picture shows the cable (dark grey) on the right side.

> **To open it later:** Undo the 4 screws under the base plate, lift off the upper assembly, disconnect the plugs. You don't need to remove the body shell.

---

## Step 13 – Wheels and first test

![Fitting the wheels](images/13_wheels.png)

1. Push the wheels (Adafruit TT motor wheel, Ø 59.8 mm) onto the outer motor shafts.
2. Switch on the battery shield. The UNO is powered through the USB cable.
3. For the programming test, you can unplug the USB cable from the battery and connect the UNO directly to your computer.
4. Upload the firmware as described in [firmware/README.md](firmware/README.md) and open the serial monitor at 115200 baud. Then run through the tests:
   - `u` ultrasonic
   - `e` eyes
   - `m` motors (lift the cat up for this)
   - `z` servo to centre, then push the tail on
5. If a wheel turns the wrong way: swap the two wires of that motor at its connector or set `MOTOR_INVERT_…` in `config.h`.
6. Put the cat on the floor and hold your hand in front of its snout for about 1 s. It gets happy and starts driving.

---

## Done! 🎉

|                                              |                                                   |
| :------------------------------------------: | :-----------------------------------------------: |
| ![Finished, angled](images/14_finished.png)  | ![Finished, side](images/15_finished_side.png)    |

**Charging and switching on:** You reach micro-USB and the switch at the back, between base plate and deck. **Extending:** base plate, deck and body flanks have an M3 grid with 10 mm spacing, see the [README](README.md#modular-grid).

### Screw check

| Step                 | M3 × 8 | other                      |
| -------------------- | ------ | -------------------------- |
| 3 Motors             | –      | 4× M3 × 25 + nut           |
| 4 Motor mounts       | 4      | –                          |
| 5 Skid, paws         | 6      | –                          |
| 6 Battery holder     | 2      | 4× M3 × 6 (shield)         |
| 7 Pillars, neck      | 6      | 4× M3 × 6 (UNO)            |
| 8 Head inside/outside| 8      | –                          |
| 9 Head, back cover   | 8      | –                          |
| 10 Tail              | –      | 2× M3 × 10 + nut, 3× M2    |
| 11 Body shell        | 4      | –                          |
| 12 Pillars below     | 4      | –                          |
| **Total**            | **42** |                            |
