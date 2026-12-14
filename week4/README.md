# Week 4 — Test and Demo (Keypad Smart Lock)

## Overview
Final reliability verification and end-to-end demo for the Arduino Uno Keypad Smart Lock finite state machine (`LOCKED`, `ENTERING`, `UNLOCKED`, `LOCKOUT`, `VERIFY_OLD_PIN`, `ENTER_NEW_PIN`) with EEPROM PIN persistence.

## 10-Scenario Test Checklist
| # | Scenario | Expected Result | Status |
|---|---|---|---|
| 1 | Initial boot / reset | LCD shows `LOCKED`, servo at `0°`, default/saved PIN loaded | Pass |
| 2 | Valid PIN entry | Press `#`, enter 4-digit PIN; servo moves to `90°`, LCD shows `UNLOCKED` | Pass |
| 3 | Auto-lock timeout (10 s) | Leave unlocked for `10s`; servo returns to `0°`, LCD shows `LOCKED` | Pass |
| 4 | Single wrong PIN | Enter 1 wrong 4-digit PIN; error tone plays, `Wrong PIN!` shown, not locked out | Pass |
| 5 | Clear entry (`*`) mid-PIN | Enter 2 digits and press `*`; entry clears without adding a failed attempt | Pass |
| 6 | 30-second lockout (3 wrong PINs) | Enter 3 wrong PINs; `LOCKOUT (30s)` starts with live countdown and ignores keys for `30s`, then resets | Pass |
| 7 | PIN change — wrong old PIN | While unlocked, press `*` and enter wrong old PIN; rejected and handled safely | Pass |
| 8 | PIN change — valid old & new PIN | While unlocked, press `*`, verify old PIN, enter new 4-digit PIN; `PIN Saved!` and locks | Pass |
| 9 | EEPROM reset persistence | Press board reset during active run; new PIN unlocks, old PIN fails | Pass |
| 10 | Cancel key (`D`) | Press `D` during entry / PIN-change states; cancels cleanly back to expected state | Pass |

## Files in `week4/`
- `sketch.ino` — Arduino FSM implementation with lockout, PIN change, and EEPROM storage
- `diagram.json` & `libraries.txt` — Wokwi simulation circuit and library configuration
- `wokwi-project.txt` — Wokwi project reference
- `demo.mp4` — End-to-end test and demo walkthrough
