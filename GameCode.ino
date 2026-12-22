/*
 * PROJECT:  Arduino Whac-A-Mole (Tape-Taupe)
 * AUTHORS:  Othmane Bahri, Titouan Dufraigne
 * HARDWARE: Arduino Mega 2560, 6x Arcade Buttons (Pull-Down), 6x LEDs,
 *           I2C 16x2 LCD (0x27), Active Buzzer
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// --- HARDWARE CONFIGURATION ---
constexpr uint8_t NUM_MOLES = 6;
constexpr uint8_t PIN_BOUTONS[NUM_MOLES] = {22, 24, 26, 28, 30, 32};
constexpr uint8_t PIN_LEDS[NUM_MOLES]    = {3, 4, 5, 6, 8, 9};
constexpr uint8_t PIN_BUZZER             = 7;

// --- GAME PARAMETERS ---
constexpr unsigned long INITIAL_TIMEOUT_MS = 1800;
constexpr unsigned long MIN_TIMEOUT_MS     = 550;
constexpr unsigned long DIFFICULTY_STEP_MS = 45;
constexpr unsigned long DEBOUNCE_MS        = 50;
constexpr uint8_t TRAP_THRESHOLD           = 8; // 20% chance (values 8 or 9 out of 0..9)

LiquidCrystal_I2C lcd(0x27, 16, 2);

int score = 0;
unsigned long reactionWindowMs = INITIAL_TIMEOUT_MS;

enum InputResult {
  INPUT_NONE,
  INPUT_CORRECT,
  INPUT_WRONG
};

// Non-blocking input listener using millis()
InputResult waitForInput(uint8_t expectedIndex, unsigned long timeoutMs) {
  unsigned long startTime = millis();

  while (millis() - startTime < timeoutMs) {
    for (uint8_t i = 0; i < NUM_MOLES; i++) {
      if (digitalRead(PIN_BOUTONS[i]) == HIGH) {
        delay(DEBOUNCE_MS);
        if (digitalRead(PIN_BOUTONS[i]) == HIGH) {
          // Wait for button release so a single press isn't counted twice
          while (digitalRead(PIN_BOUTONS[i]) == HIGH) {
            delay(10);
          }
          return (i == expectedIndex) ? INPUT_CORRECT : INPUT_WRONG;
        }
      }
    }
  }

  return INPUT_NONE;
}

void updateDisplay(const char* statusLine) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Score: ");
  lcd.print(score);

  lcd.setCursor(0, 1);
  lcd.print(statusLine);
}

void playFeedback(bool success, const char* message) {
  updateDisplay(message);

  if (success) {
    tone(PIN_BUZZER, 1000, 120);
  } else {
    tone(PIN_BUZZER, 220, 400);
  }

  delay(450);
}

void allLedsOff() {
  for (uint8_t i = 0; i < NUM_MOLES; i++) {
    digitalWrite(PIN_LEDS[i], LOW);
  }
}

void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(A0));

  for (uint8_t i = 0; i < NUM_MOLES; i++) {
    pinMode(PIN_BOUTONS[i], INPUT);
    pinMode(PIN_LEDS[i], OUTPUT);
    digitalWrite(PIN_LEDS[i], LOW);
  }
  pinMode(PIN_BUZZER, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("TAPE-TAUPE");
  lcd.setCursor(0, 1);
  lcd.print("Pret ? Go !");
  delay(1800);
  updateDisplay("En jeu...");
}

void loop() {
  uint8_t targetIndex = random(0, NUM_MOLES);
  uint8_t eventRoll   = random(0, 10);
  bool isTrap         = (eventRoll >= TRAP_THRESHOLD);

  digitalWrite(PIN_LEDS[targetIndex], HIGH);

  if (isTrap) {
    // Trap event: alert tone + warning; player must NOT press any button
    tone(PIN_BUZZER, 440, 90);
    updateDisplay("PIEGE ! Ne tapez");
    InputResult res = waitForInput(targetIndex, reactionWindowMs);
    digitalWrite(PIN_LEDS[targetIndex], LOW);

    if (res == INPUT_NONE) {
      score++;
      playFeedback(true, "Piege evite !");
    } else {
      if (score > 0) score--;
      playFeedback(false, "PIEGE !");
    }
  } else {
    // Standard mole: press the matching arcade button before timeout
    updateDisplay("Tapez la taupe!");
    InputResult res = waitForInput(targetIndex, reactionWindowMs);
    digitalWrite(PIN_LEDS[targetIndex], LOW);

    if (res == INPUT_CORRECT) {
      score++;
      if (reactionWindowMs > MIN_TIMEOUT_MS + DIFFICULTY_STEP_MS) {
        reactionWindowMs -= DIFFICULTY_STEP_MS;
      }
      playFeedback(true, "Gagne ! +1");
    } else {
      playFeedback(false, res == INPUT_WRONG ? "Mauvais bouton!" : "Trop lent !");
    }
  }

  allLedsOff();
  delay(400);
}
