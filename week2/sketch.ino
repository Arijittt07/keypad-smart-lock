#include <Keypad.h>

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

#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#include <Servo.h>

Servo lockServo;
const int SERVO_PIN = 10;
const int BUZZER_PIN = 12;

enum LockState {
  LOCKED,
  ENTERING,
  UNLOCKED,
  LOCKOUT
};

LockState currentState = LOCKED;

const char CORRECT_PIN[] = "1234";
char enteredPin[5] = "";
byte pinIndex = 0;
byte wrongAttempts = 0;

unsigned long stateStartTime = 0;
const unsigned long UNLOCK_DURATION = 10000; // 10 seconds auto-lock
const unsigned long LOCKOUT_DURATION = 15000; // 15 seconds cooldown

void showStatus(const char* line1, const char* line2 = "") {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lockServo.attach(SERVO_PIN);
  lockServo.write(0);
  pinMode(BUZZER_PIN, OUTPUT);
  showStatus("LOCKED", "Press # for PIN");
}



void loop() {
  char key = keypad.getKey();

  switch (currentState) {
    case LOCKED:
      if (key == '#') {
        pinIndex = 0;
        enteredPin[0] = '\0';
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
          delay(200); // brief pause so you can see the 4th '*'
          if (strcmp(enteredPin, CORRECT_PIN) == 0) {
            wrongAttempts = 0;
            lockServo.write(90);
            tone(BUZZER_PIN, 1200, 200);
            stateStartTime = millis();
            currentState = UNLOCKED;
            showStatus("UNLOCKED", "Auto-lock 10s");
          } else {
            wrongAttempts++;
            tone(BUZZER_PIN, 300, 400);
            pinIndex = 0;
            enteredPin[0] = '\0';
            if (wrongAttempts >= 3) {
              stateStartTime = millis();
              currentState = LOCKOUT;
              showStatus("LOCKOUT", "Wait 15s...");
            } else {
              currentState = LOCKED;
              showStatus("Wrong PIN!", "Press # to retry");
            }
          }
        }
      } else if (key == '*') {
        pinIndex = 0;
        enteredPin[0] = '\0';
        showStatus("Enter PIN:", "");
      }
      break;

    case UNLOCKED:
      if (millis() - stateStartTime >= UNLOCK_DURATION) {
        lockServo.write(0);
        tone(BUZZER_PIN, 600, 150);
        currentState = LOCKED;
        showStatus("LOCKED", "Press # for PIN");
      }
      break;

    case LOCKOUT:
      if (millis() - stateStartTime >= LOCKOUT_DURATION) {
        wrongAttempts = 0;
        currentState = LOCKED;
        showStatus("LOCKED", "Press # for PIN");
      }
      break;
  }
}