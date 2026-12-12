# Week 2: Lock State Machine & PIN Authentication

In Week 2, the hardware prototype was upgraded into a Finite State Machine (FSM) with PIN masking, failed-attempt lockout, and a non-blocking auto-lock timer using `millis()`.

## State Machine Overview
- **`LOCKED` (Default):** Servo is at `0°`. LCD displays `"LOCKED / Press # for PIN"`. Pressing `#` transitions to `ENTERING`.
- **`ENTERING`:** Reads 4 numeric digits (`0`–`9`), masks each digit as `*` on the LCD, and supports `*` to clear the current entry.
  - **Correct PIN (`1234`):** Moves servo to `90°`, plays an unlock tone, and transitions to `UNLOCKED`.
  - **Wrong PIN (< 3 attempts):** Plays an error tone, resets entry, and returns to `LOCKED`.
  - **Wrong PIN (3rd attempt):** Transitions to `LOCKOUT`.
- **`UNLOCKED`:** Servo stays at `90°`. After **10 seconds** (`millis()`), automatically relocks (`0°`) and returns to `LOCKED`.
- **`LOCKOUT`:** Blocks keypad input for **15 seconds** (`millis()`) before resetting attempts and returning to `LOCKED`.

## Files in This Folder
- `sketch.ino` — Arduino firmware implementing the 4-state FSM and non-blocking `millis()` timers.
- `diagram.json` — Wokwi circuit wiring configuration.
- `libraries.txt` — Required Arduino libraries (`Keypad`, `LiquidCrystal I2C`, `Servo`).
- `state_diagram.png` — Finite State Machine diagram showing all states and transitions.
- `demo.mp4` — Screen recording demonstrating PIN masking, lockout, unlock, and 10-second auto-lock.
