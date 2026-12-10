# keypad-smart-lock
# Keypad Smart Lock (Week 1)

A Wokwi simulation of a Keypad Smart Lock built with an Arduino Uno, a 4x4 matrix keypad, a 16x2 I2C LCD display, an SG90 servo motor, and a buzzer.

## Pin Connections
- **4x4 Keypad:** Rows on `D9, D8, D7, D6`, Columns on `D5, D4, D3, D2`
- **16x2 I2C LCD:** `SDA` -> `A4`, `SCL` -> `A5`, `VCC` -> `5V`, `GND` -> `GND`
- **SG90 Servo:** Signal -> `D10`, `V+` -> `5V`, `GND` -> `GND`
- **Buzzer:** `+` -> `D12`, `-` -> `GND`

## How to Run the Simulation
1. Open the project in **Wokwi** (or open `week1/sketch.ino` and `week1/diagram.json` in a Wokwi Arduino Uno project).
2. Ensure the `Keypad`, `LiquidCrystal I2C`, and `Servo` libraries are installed.
3. Click **Play** to start the simulation, open the **Serial Monitor** to watch key presses, and press keys on the keypad (including `A` and `B` to test the servo and buzzer).
