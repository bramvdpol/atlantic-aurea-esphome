# Aurea 5 · ESP32-S3 SuperMini prototype in the left socket

> **Goal:** control the heat pump from an ESP32-S3 SuperMini with the smallest possible build: two small perfboards, one 10k resistor, three wires. No carrier PCB, no sensors, no valves.
>
> This is the [minimal setup](../../README.md#optie-1-minimaal-ic2-voet-leeg) (ESP in the left socket, right socket empty, boiler controlled separately), built with a SuperMini instead of the MH-ET MiniKit. It is running on a real Aurea 5 hybrid since 14-12-2026.

| | |
|---|---|
| **Replaces** | the left ATmega8L. The board's silkscreen prints **IC4** there; this repo calls it **IC1** |
| **Firmware** | [`aurea-wp-supermini.yaml.example`](../../aurea-wp-supermini.yaml.example): the minimal config with UART on **TX GPIO6 / RX GPIO7** |
| **Bus** | 666 baud, 8N1, through the box's own OK1/OK2 optocouplers |
| **Power** | USB-C from a 5 V USB supply in the box. Socket pin 7 (+5 V) is **not** used |

---

## 1 · What you need

| Qty | Part | Note |
|---|---|---|
| 1 | ESP32-S3 SuperMini | 4 MB flash version |
| 2 | perfboard, 2.54 mm pitch | socket board 15 × 4 holes, SuperMini board 11 × 9 holes |
| 1 | 2×14 header, **round turned pins** preferred | must fit a **narrow DIP-28** (rows 7.62 mm apart). Break a 2.54 mm block header into two 1×14 strips |
| 2 | 1×9 male pin header, 2.54 mm | soldered onto the SuperMini (usually in the bag with it) |
| 2 | 1×9 female socket strip, 2.54 mm | on the SuperMini perfboard, so the SuperMini can be swapped |
| 1 | resistor 10 kΩ, ¼ W | RX pull-down (brown-black-orange) |
| 3 | wire, ~10–15 cm | yellow = TX, green = RX, black = GND |
| 1 | 5 V USB supply + USB-C cable | |
| – | hot glue or a small zip tie | strain relief |
| – | Kapton or electrical tape | under the SuperMini perfboard in the box |
| – | multimeter; logic analyser or USB-UART (optional) | checks |

---

## 2 · The socket

![Left socket pinout](img/01-socket-pinout.png)

Only **three** pins are used. Everything else on the header stays unconnected, **pin 7 (+5 V) included**. See [WIRING.md](../../WIRING.md) for the circuit behind them.

| Socket pin | AVR pin | Function | Goes to |
|:-:|:-:|---|---|
| **26** | PC3 | TX → R14 1k → T2 → OK2 → outdoor unit | SuperMini **GPIO6** |
| **27** | PC4 | RX ← R9 4k7 ← OK1 ← outdoor unit | SuperMini **GPIO7** + 10k to GND |
| **22** | GND | logic ground | SuperMini **G** |
| 7 | VCC | +5 V from the LM7805 | **nothing** |

> **Why the 10k?** OK1's emitter swings to ~5 V. With R9 (4k7) on the box and the 10k to GND, pin 27 sees about 5 × 10 / 14.7 ≈ **3.4 V**, which is safe for the ESP32 and still a clean high.

---

## 3 · Socket board layout

![Socket board layout](img/02-perfboard-layout.png)

Everything is drawn from the **top (solder) side**. Seen from there, the numbering is the same as in the box, so nothing is mirrored.

---

## 4 · SuperMini board

![SuperMini connections](img/03-supermini.png)

The SuperMini gets male headers and plugs into two female socket strips on its own perfboard. The pin rows are **15.24 mm apart**, which is six hole pitches: two socket rows with **five empty rows** between them.

![SuperMini perfboard](img/05-supermini-perfboard.png)

Each wire goes through the hole **next to** its pin, **just outside** the SuperMini's outline, and is bridged to the pin on the solder side. That keeps every wire clear of the module.

| Wire | Pin | Entry hole (component side) |
|---|---|---|
| 🟢 green (from pin 27) | **7** | one hole to the **left** of pin 7 (antenna end) |
| 🟡 yellow (from pin 26) | **6** | one hole **above** pin 6 |
| ⚫ black (from pin 22) | **G** | one hole **below** G |

> **The solder side is mirrored.** Flip the board over and the USB end is on the **left**. Use picture B when you solder. The SuperMini pin layout shown is the common one: go by the labels printed on your own board.

---

## 5 · Assembly, step by step

### Socket board

1. **Cut** the first perfboard to 15 holes long × 4 holes wide. Do not let it stick out on the left: that is the mains side of the box (OK1/OK2 bus side, R15/R16, D7/D8) and the RESET switch.
2. **Mark** the top side with a marker: **"1"** at the bottom-left corner and **"◀ NOTCH"** on the left edge.
3. **Fit the header strips** in hole rows 1 and 4 (two empty rows between them). Push the **short ends up from below**, so the long pins point down. Solder one end pin of each strip, check that the strips are straight and parallel, then solder the rest.
4. **Fit the 10k resistor** over the empty row just below the top strip. Bend the legs up into the **pin 27** and **pin 22** pads and solder them. Make sure the legs do not touch pads 23–26.

### SuperMini board

5. **Headers on the SuperMini.** Push the two 1×9 male headers into the female socket strips, set the SuperMini on top (chips up), and solder the headers to the SuperMini. The sockets act as a jig, so the pins come out straight and the right distance apart.
6. **Cut** the second perfboard to 11 × 9 holes.
7. **Fit the socket strips** on that board: rows 2 and 8 (five empty rows between), columns 2–10. Plug the SuperMini (with its headers) into them while you solder, so the spacing is guaranteed. Then take the SuperMini out again: keep the heat away from it in the next steps.
8. **Mark** the component side with **"USB →"** on the right edge.

### Wires

9. **Strip and tin** the three wires.
10. **Socket board side** (picture in section 3):
    - 🟡 yellow → **pin 26**
    - 🟢 green → **pin 27** (on the same pad as the resistor leg)
    - ⚫ black → **pin 22** (on the same pad as the other resistor leg)
11. **SuperMini board side** (picture in section 4): push each wire through its entry hole from the component side and solder it on the solder side. Then make a **solder bridge** to its socket pin, or bend the wire's tinned end over to the pin pad:
    - 🟢 green → hole left of **7** → bridge to **7**
    - 🟡 yellow → hole above **6** → bridge to **6**
    - ⚫ black → hole below **G** → bridge to **G**
    - **5V** and **3V3** get nothing.
12. **Strain relief** on both boards: a dab of hot glue or a zip tie over the wires, so pulling on a wire never levers the header out of the box socket.

### Checks (no power anywhere)

13. **Multimeter:**

    | Measure | Expect |
    |---|---|
    | pin 27 ↔ pin 22 | **10 kΩ** |
    | pin 26 ↔ pin 22, pin 26 ↔ pin 27 | open |
    | pin 7 ↔ every other pin | open |
    | pin 26 ↔ SuperMini 6 | continuity |
    | pin 27 ↔ SuperMini 7 | continuity |
    | pin 22 ↔ SuperMini G | continuity |
    | SuperMini 6 ↔ 7, 6 ↔ G, 7 ↔ G | open (no bridge too far) |

    Measure the SuperMini side on the **socket pins with the SuperMini unplugged**, then once more with it plugged in.

---

## 6 · Firmware

[`aurea-wp-supermini.yaml.example`](../../aurea-wp-supermini.yaml.example) is [`aurea-wp-minimaal.yaml.example`](../../aurea-wp-minimaal.yaml.example) with these changes, each marked `PROTOTYPE` in the file:

| Change | Why |
|---|---|
| `esp32:` board `esp32-s3-devkitc-1`, variant `esp32s3`, `flash_size: 4MB` | the SuperMini has 4 MB flash; the DevKitC profile assumes 8 MB |
| `logger: hardware_uart: USB_SERIAL_JTAG` | logs over the USB-C port |
| `uart:` TX **GPIO6**, RX **GPIO7** | the wiring above |
| `external_components:` from GitHub, pinned to commit `4c1e567` | builds without a local copy of `components/`, e.g. in the Home Assistant ESPHome Device Builder |
| no `status_led:` | GPIO2 is not an LED on the SuperMini (it has a WS2812 on GPIO48) |
| first boot: mode **handmatig**, stand **0** | nothing runs until you choose |
| setpoint and heating-curve points max **40 °C**, curve 35 °C at −10 / 25 °C at +15, noodrem **43 °C** | a direct (unmixed) floor heating circuit. Raise these for radiators |
| optional **room thermostat from Home Assistant** (marked `PROTOTYPE-THERMOSTAT`) | see section 9. Delete those parts if you don't want it |

### Build and first flash

14. Copy it over `aurea-wp.yaml`, the same way as the minimal example, and fill in `secrets.yaml` from [`secrets.yaml.example`](../../secrets.yaml.example):

    ```bash
    cp aurea-wp-supermini.yaml.example aurea-wp.yaml
    ```

    In the Home Assistant ESPHome Device Builder, paste the file's contents into a new device called `aurea-wp`. ESPHome 2026.10.0 or newer is needed.
15. Compile, then download the **factory** image. In the Device Builder: ⋮ → **Install** → **Manual download** → **Factory format** (`firmware.factory.bin`).
16. Plug the SuperMini into your PC over USB-C, **out of the box**. In Chrome, open **web.esphome.io** → **Connect** → pick its COM port → **Install** → choose `firmware.factory.bin`.
    - No port, or it won't connect: hold **BOOT**, tap **RESET**, release BOOT, try again.
17. Click **Logs** on the same page and check that it joins your Wi-Fi. Home Assistant finds it as **Aurea Warmtepomp**; it asks for the `api_encryption` key from your secrets.

After this first flash, updates go over Wi-Fi. **Every update restarts the ESP**, so the unit drops out for a moment: don't flash during a heating run you're measuring.

### Bench test

18. Turn on **Debug frames** (group Diagnose). With a logic analyser or USB-UART on **GPIO6**, check that frames come out at **666 baud 8N1**.
19. **Communicatie** stays off on the bench: there is no outdoor unit to answer yet.

---

## 7 · Into the control box

![Control box overview](img/04-control-box.png)

20. **Switch the box off at the mains and unplug it.** The OUTDOOR UNIT terminals and everything left of OK1/OK2 carry mains potential.
21. **Pull both ATmegas** (IC1/IC4 left, IC2 right). Lever them out evenly from both ends with a small flat screwdriver. Store them with the box: they put it back to stock.
   - IC2 comes out too, as in the [minimal setup](../../README.md#optie-1-minimaal-ic2-voet-leeg). Left in, it keeps talking to the left socket over pins 2/3, and its emergency bridge can switch K1/K2.
22. **Press the socket board into the left socket**: **"◀ NOTCH"** to the left, **"1"** at the bottom-left. Check that all 28 pins went into the socket and none folded under.
23. **Lay the SuperMini board** to the right, over the empty IC2 area, solder side down on a piece of Kapton or tape, away from the optos.
24. **Plug in USB-C** from the 5 V supply.
25. **Close up and power on.**

---

## 8 · First run

26. Open the ESPHome web page (`http://aurea-wp.local`) or Home Assistant and check that **Communicatie** turns on.
27. The firmware starts in mode **handmatig** at stand **0**. Set **Handmatige stand** to 1 or 2 with **Systeem** on. Check Aanvoer, Retour, Buiten, Vermogen and Compressor.
28. Only then switch **Modus** to **stooklijn**, **kamertemperatuur** or **auto**.

> **Fail-safes in the firmware:** if no valid telegram arrives for more than 60 s, the stand drops to 0. Above **Noodrem aanvoer** (43 °C here) the system switches off until the supply is 5 °C lower.

---

## 9 · Optional: room thermostat from Home Assistant

The `PROTOTYPE-THERMOSTAT` parts let a thermostat that is already in Home Assistant drive mode **kamertemperatuur**. It was built for a tado° Smart Thermostat X; any `climate` entity with a `temperature` attribute and a room temperature sensor works.

1. Set the two entity ids under `substitutions:`:

   ```yaml
   thermostat_temp: sensor.smart_thermostat_x_temperature   # room temperature
   thermostat_climate: climate.smart_thermostat_x           # setpoint (attribute "temperature") and on/off
   ```
2. Flash, and set **Modus** to **kamertemperatuur**.

What it does, every 30 s on the ESP itself (no Home Assistant automation needed):

- While Home Assistant is connected, it copies the room temperature to **Kamertemperatuur extern** and the setpoint to **Gewenste kamertemperatuur**. Repeating it keeps the room temperature "fresh" even when it doesn't change.
- Thermostat **off** → target 5 °C (frost protection).
- Home Assistant or the thermostat gone longer than **Verlooptijd kamertemperatuur** (30 min): the unit runs on the **heating curve** instead of switching off, and **Kamer: terugval op stooklijn** turns on. When the room temperature returns, it goes back to room control by itself. Changing the mode by hand ends the fallback.

> The thermostat keeps controlling whatever it controlled before. If it also runs your CV boiler, the boiler and the heat pump both heat when the room is below its setpoint.

---

## Troubleshooting

| Symptom | Check |
|---|---|
| No communication at all | Pin 26/27 swapped? GPIO6/7 swapped in the YAML? Header in the wrong way round (notch)? |
| ESP restarts | An OTA update always restarts it; check the uptime sensor. Otherwise: USB supply or cable. The ESP must **not** be fed from pin 7 |
| RX stays high or garbage | 10k missing or not between pin 27 and pin 22 |
| Header loose in the socket | square pins in a stamped socket: use turned pins |
| Kamertemperatuur ontvangen stays off | entity ids under `substitutions:`; is the device connected to Home Assistant? |

---

*Not approved by Atlantic or Chofu; may void the warranty. See the disclaimer in the [main README](../../README.md). The original chips restore the box to stock.*
