#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <EEPROM.h>

const byte ROWS = 4, COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo lockServo;
const int SERVO_PIN = 10;
const int BUZZER_PIN = 12;

enum LockState {
  LOCKED,
  ENTERING,
  UNLOCKED,
  LOCKOUT,
  VERIFY_OLD_PIN,
  ENTER_NEW_PIN
};

LockState currentState = LOCKED;

// EEPROM layout: [0] = magic byte (0xA5), [1..4] = 4-digit PIN
const int EEPROM_MAGIC_ADDR = 0;
const byte EEPROM_MAGIC_VAL = 0xA5;
const int EEPROM_PIN_ADDR   = 1;

char storedPin[5] = "1234";
char enteredPin[5] = "";
byte pinIndex = 0;
byte wrongAttempts = 0;

unsigned long stateStartTime = 0;
unsigned long lastCountdownUpdate = 0;
const unsigned long UNLOCK_DURATION  = 10000; // 10 seconds auto-lock
const unsigned long LOCKOUT_DURATION = 30000; // 30 seconds lockout

void showStatus(const char* line1, const char* line2 = "") {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}

void savePinToEEPROM(const char* newPin) {
  EEPROM.update(EEPROM_MAGIC_ADDR, EEPROM_MAGIC_VAL);
  for (byte i = 0; i < 4; i++) {
    EEPROM.update(EEPROM_PIN_ADDR + i, newPin[i]);
    storedPin[i] = newPin[i];
  }
  storedPin[4] = '\0';
}

void loadPinFromEEPROM() {
  if (EEPROM.read(EEPROM_MAGIC_ADDR) != EEPROM_MAGIC_VAL) {
    savePinToEEPROM("1234");
  } else {
    for (byte i = 0; i < 4; i++) {
      char c = EEPROM.read(EEPROM_PIN_ADDR + i);
      storedPin[i] = (c >= '0' && c <= '9') ? c : '1';
    }
    storedPin[4] = '\0';
  }
}

void resetInput() {
  pinIndex = 0;
  enteredPin[0] = '\0';
}

void triggerLockout() {
  stateStartTime = millis();
  lastCountdownUpdate = 0;
  currentState = LOCKOUT;
  showStatus("LOCKOUT (30s)", "Wait 30s...");
}

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lockServo.attach(SERVO_PIN);
  lockServo.write(0);
  pinMode(BUZZER_PIN, OUTPUT);

  loadPinFromEEPROM();
  Serial.print("Loaded PIN: ");
  Serial.println(storedPin);

  showStatus("LOCKED", "Press # for PIN");
}

void loop() {
  char key = keypad.getKey();

  switch (currentState) {
    case LOCKED:
      if (key == '#') {
        resetInput();
        currentState = ENTERING;
        showStatus("Enter PIN:", "");
      }
      break;

    case ENTERING:
      if (key >= '0' && key <= '9' && pinIndex < 4) {
        enteredPin[pinIndex++] = key;
        enteredPin[pinIndex] = '\0';
        lcd.setCursor(pinIndex - 1, 1);
        lcd.print('*');
        tone(BUZZER_PIN, 800, 50);

        if (pinIndex == 4) {
          delay(200);
          if (strcmp(enteredPin, storedPin) == 0) {
            wrongAttempts = 0;
            lockServo.write(90);
            tone(BUZZER_PIN, 1200, 200);
            stateStartTime = millis();
            currentState = UNLOCKED;
            showStatus("UNLOCKED (10s)", "* to Change PIN");
          } else {
            wrongAttempts++;
            tone(BUZZER_PIN, 300, 400);
            resetInput();
            if (wrongAttempts >= 3) {
              triggerLockout();
            } else {
              currentState = LOCKED;
              showStatus("Wrong PIN!", "Press # to retry");
            }
          }
        }
      } else if (key == '*') {
        resetInput();
        showStatus("Enter PIN:", "");
      } else if (key == 'D') {
        resetInput();
        currentState = LOCKED;
        showStatus("LOCKED", "Press # for PIN");
      }
      break;

    case UNLOCKED:
      if (key == '*') {
        resetInput();
        currentState = VERIFY_OLD_PIN;
        showStatus("Old PIN:", "D to Cancel");
      } else if (millis() - stateStartTime >= UNLOCK_DURATION) {
        lockServo.write(0);
        tone(BUZZER_PIN, 600, 150);
        currentState = LOCKED;
        showStatus("LOCKED", "Press # for PIN");
      }
      break;

    case VERIFY_OLD_PIN:
      if (key >= '0' && key <= '9' && pinIndex < 4) {
        enteredPin[pinIndex++] = key;
        enteredPin[pinIndex] = '\0';
        lcd.setCursor(pinIndex - 1, 1);
        lcd.print('*');
        tone(BUZZER_PIN, 800, 50);

        if (pinIndex == 4) {
          delay(200);
          if (strcmp(enteredPin, storedPin) == 0) {
            wrongAttempts = 0;
            resetInput();
            tone(BUZZER_PIN, 1100, 150);
            currentState = ENTER_NEW_PIN;
            showStatus("New 4-Digit PIN:", "");
          } else {
            wrongAttempts++;
            tone(BUZZER_PIN, 300, 400);
            resetInput();
            lockServo.write(0);
            if (wrongAttempts >= 3) {
              triggerLockout();
            } else {
              currentState = LOCKED;
              showStatus("Wrong Old PIN!", "Press # for PIN");
            }
          }
        }
      } else if (key == '*') {
        resetInput();
        showStatus("Old PIN:", "D to Cancel");
      } else if (key == 'D') {
        resetInput();
        stateStartTime = millis();
        currentState = UNLOCKED;
        showStatus("UNLOCKED (10s)", "* to Change PIN");
      }
      break;

    case ENTER_NEW_PIN:
      if (key >= '0' && key <= '9' && pinIndex < 4) {
        enteredPin[pinIndex++] = key;
        enteredPin[pinIndex] = '\0';
        lcd.setCursor(pinIndex - 1, 1);
        lcd.print('*');
        tone(BUZZER_PIN, 800, 50);

        if (pinIndex == 4) {
          delay(200);
          savePinToEEPROM(enteredPin);
          resetInput();
          tone(BUZZER_PIN, 1400, 250);
          showStatus("PIN Saved!", "Locking...");
          delay(1000);
          lockServo.write(0);
          currentState = LOCKED;
          showStatus("LOCKED", "Press # for PIN");
        }
      } else if (key == '*') {
        resetInput();
        showStatus("New 4-Digit PIN:", "");
      } else if (key == 'D') {
        resetInput();
        stateStartTime = millis();
        currentState = UNLOCKED;
        showStatus("UNLOCKED (10s)", "* to Change PIN");
      }
      break;

    case LOCKOUT: {
      unsigned long elapsed = millis() - stateStartTime;
      if (elapsed >= LOCKOUT_DURATION) {
        wrongAttempts = 0;
        currentState = LOCKED;
        showStatus("LOCKED", "Press # for PIN");
      } else if (millis() - lastCountdownUpdate >= 1000) {
        lastCountdownUpdate = millis();
        unsigned long remaining = (LOCKOUT_DURATION - elapsed + 999) / 1000;
        lcd.setCursor(0, 1);
        lcd.print("Wait ");
        lcd.print(remaining);
        lcd.print("s...   ");
      }
      break;
    }
  }
}
