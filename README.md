# Heating Controller

An ESP32 room heating controller for a gas boiler. The control logic is written in plain C and tested on a computer before it runs on hardware.

**Status:** in development. The control logic comes first; no hardware is connected yet.

## What it does

The controller measures room temperature and asks the boiler for heat through its room thermostat input, like a normal on/off thermostat. It does not touch the gas valve, the ignition or any of the boiler's own safety circuits.

## Safety rules

Each rule gets at least one automated test.

| # | Rule | Tested |
|---|---|---|
| R1 | Heating turns off immediately if the sensor reading is invalid (`NAN`) or outside 0–40 °C. | [x] |
| R3 | Heating turns off immediately if the room is above 25 °C. | [x] |
| R4 | Normal on/off changes are at least 5 minutes apart. | [x] |
| R5 | R1–R3 ignore the 5-minute wait when turning off. Turning back on always respects it. | [x] |
| R6 | After a restart, heating stays off for at least 5 minutes. | [x] |
| R7 | After a sensor fault clears, the controller returns to `IDLE`, not straight to `HEATING`. | [x] |

These rules depend on the hardware and are checked by hand:

| # | Rule | Checked |
|---|---|---|
| H1 | The relay is off while the ESP32 starts, and when it has no power. | [ ] |
| H2 | Heating control keeps working without Wi-Fi. | [ ] |
| H3 | A watchdog restarts the ESP32 if the program freezes. | [ ] |

## Control logic

The controller uses hysteresis, so it does not switch rapidly around the target temperature:

- Heating turns on when $T < T_{\text{target}} - 0.3\ ^\circ\text{C}$
- Heating turns off when $T > T_{\text{target}} + 0.3\ ^\circ\text{C}$

```mermaid
stateDiagram-v2
    [*] --> IDLE
    IDLE --> HEATING: too cold and 5 min passed
    HEATING --> IDLE: warm enough and 5 min passed
    HEATING --> IDLE: above 25 °C
    IDLE --> FAULT: sensor fault
    HEATING --> FAULT: sensor fault
    FAULT --> IDLE: sensor OK again
```

## Hardware

| Part | Purpose |
|---|---|
| ESP32 development board | Runs the controller |
| SHT31 sensor | Measures room temperature |
| Relay module with dry contacts | Switches the boiler's thermostat input |
| 4 push buttons | Set the target temperature and use the menu |
| 5-inch display | Shows temperature and status (model not chosen yet) |

**Boiler:** Immergas Victrix EXA

**Backup:** the original wired thermostat stays connected in parallel and is set to about 16 °C. If the controller loses power, its relay opens and the old thermostat keeps the house from getting too cold.

> **Warning:** Thermostat wires can carry 230 V. Before any wiring, switch off the boiler at the mains and have a qualified person test the wires. Check the terminals in the manual for the exact boiler model. The low-voltage relay setup described here must not be used on a 230 V thermostat circuit.

## Project structure

```
heating-controller/
├── platformio.ini
├── lib/heating/         Control logic in plain C, no hardware code
│   ├── heating.h
│   └── heating.c
├── src/                 Hardware code (Arduino framework)
│   ├── main.cpp
│   ├── config.h         Pins, limits and default target
│   ├── sensor.cpp/.h
│   ├── relay.cpp/.h
│   ├── buttons.cpp/.h
│   └── display.cpp/.h
└── test/test_heating/   Tests that run on a computer
    └── test_main.c
```

`lib/heating/` never includes `Arduino.h`. It takes numbers in and returns on or off, so it can be tested without an ESP32 and moved to another board unchanged.

## Build and test

You need [VS Code](https://code.visualstudio.com/) with the PlatformIO extension. Run these in the PlatformIO terminal:

```bash
pio test -e native             # test the control logic on your computer
pio run -e esp32dev            # build the firmware
pio run -e esp32dev -t upload  # upload it to the ESP32
pio device monitor             # show the serial output
```

## Roadmap

- [x] Control logic and tests
- [ ] Temperature sensor
- [ ] Relay, tested with an LED in place of the boiler
- [ ] Buttons
- [ ] Display
- [ ] Failure tests on the desk
- [ ] Installation next to the existing thermostat
- [ ] Wi-Fi logging
- [ ] Before and after comparison: temperature swing and burner starts

## Use of AI

I used Claude (Anthropic) as a tutor and reviewer.

- **Written by me:** the control logic in `lib/heating/heating.c`, with guidance and code reviews from Claude.
- **Written by Claude:** the automated tests, the test reports, the first version of this README, and the file templates, including `heating.h`.

The tests found one bug in my logic (rule R7), which I then fixed.

## Author

Jan Szerling, BSc Mechatronics Engineering student at the University of Southern Denmark (SDU)
