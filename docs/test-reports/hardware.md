# Test Report: Hardware

| | |
|---|---|
| **Result** | **NOT RUN: no hardware yet** |
| **Tested by** | |
| **Date** | |
| **Firmware commit** | |

Do these on the desk with **nothing connected to the relay contacts**. Fill in the results by hand. Do not connect the boiler until every test passes.

| # | Test | Steps | Expected | Result |
|---|---|---|---|---|
| H1a | Relay at power-up | Plug in the ESP32 and listen to the relay | It never clicks on during start-up | Not run |
| H1b | Relay without power | Turn heating on, then unplug the ESP32 | The relay opens | Not run |
| H2 | No Wi-Fi | Turn off the router while it is heating | Heating control carries on normally | Not run |
| H3 | Watchdog | Load a test version that freezes on purpose | The ESP32 restarts and the relay is off | Not run |
| R1 | Sensor unplugged | Pull out the sensor while it is heating | The relay turns off immediately | Not run |
| R4 | 5-minute wait | Warm and cool the sensor by hand | Normal changes are at least 5 minutes apart | Not run |
| R6 | Restart | Press the reset button with a cold sensor | The relay stays off for 5 minutes | Not run |
| - | Sensor accuracy | Compare with a good thermometer for 30 minutes | Within 0.5 °C, or the difference is noted | Not run |

## Notes

