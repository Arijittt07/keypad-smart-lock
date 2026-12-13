# Week 3 — Security Features (Keypad Smart Lock)

## What Was Added
- **30-Second Lockout:** Triggers a non-blocking `30000 ms` (`millis()`) lockout with a live LCD countdown after 3 incorrect PIN attempts, resetting failed attempts once the timer expires.
- **PIN Change Flow:** Pressing `*` while `UNLOCKED` prompts for the current PIN first; on verification, it moves to new-PIN entry and updates the stored 4-digit PIN.
- **EEPROM Persistence:** Saves a magic signature byte (`0xA5`) at address `0` and the 4-digit PIN across addresses `1–4` using `EEPROM.update()`, loading it automatically on boot.

## Simulation & Persistence Note
In Wokwi simulation, stopping and restarting a session can reset simulated EEPROM state. To demonstrate non-volatile persistence in the demo video, the PIN is changed during an active run and the Arduino Uno's **Reset button** is pressed mid-simulation, showing the new PIN remains active while the old PIN is rejected.

## Links
- **Wokwi Simulation:** `(https://wokwi.com/projects/482972956732321793)`
