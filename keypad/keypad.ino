
#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Servo
Servo doorServo;
#define SERVO_PIN 18

#define LOCKED 0
#define UNLOCKED 90

// LEDs and buzzer
#define GREEN_LED 19
#define RED_LED 5
#define BUZZER 4

// Keypad
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {13, 14, 27, 26};
byte colPins[COLS] = {25, 33, 32, 23};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

// Password
String correctPassword = "1234";
String enteredPassword = "";

const int MAX_LENGTH = 6;

int wrongAttempts = 0;
const int MAX_ATTEMPTS = 3;

// Display stars
void displayStars() {

  lcd.setCursor(0, 1);
  lcd.print("                ");

  lcd.setCursor(0, 1);
  lcd.print("Password: ");

  for (int i = 0; i < enteredPassword.length(); i++) {
    lcd.print("*");
  }
}

// Turn off indicators
void clearIndicators() {

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);
}

// Lock door
void lockDoor() {

  doorServo.write(LOCKED);

  lcd.clear();
  lcd.print("Door Locked");

  digitalWrite(GREEN_LED, LOW);
}

// Correct password
void unlockDoor() {

  clearIndicators();

  digitalWrite(GREEN_LED, HIGH);

  lcd.clear();
  lcd.print("Access Granted");

  lcd.setCursor(0, 1);
  lcd.print("Door Unlocked");

  doorServo.write(UNLOCKED);

  delay(5000);

  doorServo.write(LOCKED);

  digitalWrite(GREEN_LED, LOW);

  lcd.clear();
  lcd.print("Door Locked");

  delay(1500);

  enteredPassword = "";
  wrongAttempts = 0;

  lcd.clear();
  lcd.print("Enter Password");
}

// Incorrect password
void wrongPassword() {

  wrongAttempts++;

  lcd.clear();
  lcd.print("Access Denied");

  lcd.setCursor(0, 1);
  lcd.print("Wrong Password");

  tone(BUZZER, 1000, 300);

  delay(2000);

  enteredPassword = "";

  if (wrongAttempts >= MAX_ATTEMPTS) {

    lcd.clear();
    lcd.print("SECURITY ALERT!");

    lcd.setCursor(0, 1);
    lcd.print("Access Blocked");

    digitalWrite(RED_LED, HIGH);

    // Sound alarm
    for (int i = 0; i < 5; i++) {
      tone(BUZZER, 1500);
      delay(300);

      noTone(BUZZER);
      delay(200);
    }

    noTone(BUZZER);

    delay(3000);

    digitalWrite(RED_LED, LOW);

    wrongAttempts = 0;
  }

  lcd.clear();
  lcd.print("Enter Password");
}

// Check password
void checkPassword() {

  if (enteredPassword == correctPassword) {

    unlockDoor();

  } else {

    wrongPassword();

  }
}

void setup() {

  Serial.begin(115200);

  // LED and buzzer pins
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  clearIndicators();

  // LCD setup
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  // Servo setup
  doorServo.setPeriodHertz(50);
  doorServo.attach(SERVO_PIN, 500, 2400);

  doorServo.write(LOCKED);

  lcd.setCursor(0, 0);
  lcd.print("SMART DOOR LOCK");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);

  lcd.clear();
  lcd.print("Enter Password");
}

void loop() {

  char key = keypad.getKey();

  if (key) {

    // Clear password
    if (key == '*') {

      enteredPassword = "";
      displayStars();

    }

    // Submit password
    else if (key == '#') {

      if (enteredPassword.length() > 0) {
        checkPassword();
      }

    }

    // Enter numbers
    else if (key >= '0' && key <= '9') {

      if (enteredPassword.length() < MAX_LENGTH) {

        enteredPassword += key;

        displayStars();

      }

    }
  }
}
