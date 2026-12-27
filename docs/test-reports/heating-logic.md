# Test Report: Heating Logic

| | |
|---|---|
| **Result** | **PASS: 20 of 20 tests passed** |
| **Date** | 27 December 2026 |
| **Code tested** | `lib/heating/heating.c`, commit `638d420` plus the R7 fix (not committed when tested) |
| **Test file** | `test/test_heating/test_main.c` |
| **Tools** | GCC 11.4.0 on Linux, Unity 2.7.2 |
| **Hardware** | None. The logic ran on a computer with made-up temperatures and times. |

The tests and this report were written by Claude (AI) from the rules in `README.md`. The heating logic was written by Jan Szerling.

## Summary

All rules pass. The first run found one problem: after a long sensor fault, the controller went straight to `HEATING` instead of stopping at `IDLE` first, which broke rule R7. The code was fixed and all tests were run again.

| Run | Passed | Result |
|---|---|---|
| 1: before the fix | 19 of 20 | Fail (R7) |
| 2: after the fix | 20 of 20 | Pass |

The tables below show run 2.

## Results by rule

| Rule | Tests | Passed | Result |
|---|---|---|---|
| R1: invalid reading turns heating off | 5 | 5 | Pass |
| R3: above 25 °C turns heating off | 2 | 2 | Pass |
| R4: changes at least 5 minutes apart | 4 | 4 | Pass |
| R5: safety shutdowns skip the wait | 3 | 3 | Pass |
| R6: off for 5 minutes after a restart | 1 | 1 | Pass |
| R7: a cleared fault returns to `IDLE` | 2 | 2 | Pass |
| Hysteresis: on below, off above the target | 3 | 3 | Pass |
| **Total** | **20** | **20** | **Pass** |

There is no R2. It was removed from the README together with the sensor age check.

## All tests

| Test | What it checks | Result |
|---|---|---|
| `R1_nan_turns_off` | `NAN` gives `FAULT` and off | Pass |
| `R1_below_0_turns_off` | −0.1 °C gives `FAULT` and off | Pass |
| `R1_above_40_turns_off` | 40.1 °C gives `FAULT` and off | Pass |
| `R1_ds18b20_error_values` | −127 °C and 85 °C give `FAULT` and off | Pass |
| `R1_0_and_40_are_valid` | Exactly 0 and 40 °C are not faults | Pass |
| `R3_above_25_turns_off` | 25.1 °C turns off, even with a target of 30 °C | Pass |
| `R3_exactly_25_keeps_heating` | Exactly 25 °C does not trigger the rule | Pass |
| `R4_turning_on_waits_5_min` | Off at 299,999 ms, on at 300,000 ms | Pass |
| `R4_turning_off_waits_5_min` | On at 299,999 ms, off at 300,000 ms | Pass |
| `R4_every_change_restarts_the_wait` | Full on, off, on cycle with a wait each time | Pass |
| `R4_works_when_millis_overflows` | The wait is correct across the 49.7-day overflow | Pass |
| `R5_fault_is_immediate_then_waits` | A fault stops at once; restarting waits 5 minutes | Pass |
| `R5_overheat_is_immediate_then_waits` | Overheating stops at once; restarting waits 5 minutes | Pass |
| `R5_repeated_fault_does_not_restart_wait` | Repeated bad readings do not reset the timer | Pass |
| `R6_stays_off_after_restart` | Off for the first 5 minutes at 10 °C | Pass |
| `R7_short_fault_returns_to_idle` | Fault clears after 1 second: `IDLE`, off | Pass |
| `R7_long_fault_returns_to_idle` | Fault clears after 10 minutes: `IDLE` | Pass |
| `hysteresis_turns_on_below_20_7` | Target 21: off at 20.75 °C, on at 20.65 °C | Pass |
| `hysteresis_turns_off_above_21_3` | Target 21: on at 21.25 °C, off at 21.35 °C | Pass |
| `hysteresis_keeps_state_at_target` | At 21 °C, it keeps doing what it was doing | Pass |

## The problem found in run 1

**Test:** `test_R7_long_fault_returns_to_idle`
**Output:** `Expected 0 Was 1` (expected `IDLE`, got `HEATING`)

**Cause:** when a fault cleared, the state changed to `IDLE` and the function carried on. If the room was cold and the boiler had been off for 5 minutes, the switch-on rule ran in the same call and changed the state to `HEATING`.

**Risk:** low. The 5-minute wait was still respected, but a loose sensor cable could have started the boiler on its first good reading.

**Fix:** the function now returns `false` right after setting the state to `IDLE`. Heating can start on the next call at the earliest.

## How good are the tests?

**Coverage:** the tests ran 100% of the lines (23 of 23) and 100% of the branches (28 of 28) in `heating.c`.

**Deliberate bugs:** 14 bugs were put into copies of the fixed code, one at a time. Each one made at least one test fail.

| Deliberate bug | Caught |
|---|---|
| `NAN` check removed | Yes |
| Lower limit −10 instead of 0 °C | Yes |
| Upper limit 100 instead of 40 °C | Yes |
| Overheat limit 30 instead of 25 °C | Yes |
| Wait of 4 minutes instead of 5 | Yes |
| `>` instead of `>=` in the wait | Yes |
| Hysteresis gap of 1.0 instead of 0.6 °C | Yes |
| No hysteresis gap | Yes |
| Time not saved on a fault | Yes |
| Time not saved on overheating | Yes |
| Fault never clears | Yes |
| R7 fix removed | Yes |
| Time not saved when turning on | Yes |
| Time not saved when turning off | Yes |

The last two were missed by the first version of the tests, so `R4_every_change_restarts_the_wait` was added.

**Memory and undefined behaviour:** no problems found by AddressSanitizer or UndefinedBehaviorSanitizer.

## Not tested

- **Real hardware:** see [hardware.md](hardware.md).
- **PlatformIO:** the test file was built directly with GCC, because PlatformIO could not download its packages where the tests ran. `pio test -e native` still has to be run on the development computer.
- **ESP32 firmware build:** not checked.
- **Invalid targets:** the function does not check `target`. If it were `NAN` while heating, only the 25 °C limit or a sensor fault would turn heating off. The button code should keep the target within a sensible range.
- **R6 in the real program:** it depends on `main.cpp` starting with `{ IDLE, 0 }`, and `main.cpp` is not written yet.

## Run the tests again

In the PlatformIO terminal:

```bash
pio test -e native
```
