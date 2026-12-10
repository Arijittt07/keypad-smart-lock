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

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.print("Lock Ready");
  lockServo.attach(SERVO_PIN);
  lockServo.write(0);
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    lcd.print(key);
    Serial.println(key);
  }
  if (key == 'A' ) {
    lockServo.write(90);
    tone(BUZZER_PIN, 1000, 150);
  }

  if (key == 'B') {
    lockServo.write(0);
    tone(BUZZER_PIN, 600, 1500);

  }
}
