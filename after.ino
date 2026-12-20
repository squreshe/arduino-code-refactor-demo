/*
  AFTER: pedestrian crossing, refactored.

  - Non-blocking state machine (millis(), no delay())
  - Button is checked on every loop, debounced, and the request is
    remembered, so a quick press is never missed
  - Named pins and timings in one place
  - One function sets the lights, so states can't leave a wrong LED on
  - Serial log of every state change for easy debugging

  Author: Saad Qureshi
  License: MIT
*/

// ---------------- Pins ----------------
const uint8_t PIN_CAR_RED    = 13;
const uint8_t PIN_CAR_YELLOW = 12;
const uint8_t PIN_CAR_GREEN  = 11;
const uint8_t PIN_WALK       = 10;
const uint8_t PIN_BUZZER     = 8;
const uint8_t PIN_BUTTON     = 2;   // to GND, uses INPUT_PULLUP

// ---------------- Timings (ms) ----------------
const unsigned long MIN_GREEN_MS = 5000;  // cars always get at least this
const unsigned long YELLOW_MS    = 2000;
const unsigned long WALK_MS      = 5000;
const unsigned long CLEAR_MS     = 1500;  // all red before cars go again
const unsigned long BEEP_MS      = 250;   // buzzer on/off period while walking
const unsigned long DEBOUNCE_MS  = 30;
const unsigned int  BEEP_HZ      = 1000;

// ---------------- State ----------------
enum class State : uint8_t { CarsGo, CarsSlow, Walk, Clear };

State state = State::CarsGo;
unsigned long stateStart = 0;
bool walkRequested = false;
bool beepOn = false;

// Debounce
bool lastRawButton = HIGH;
bool stableButton  = HIGH;
unsigned long lastBounceMs = 0;

// ---------------- Helpers ----------------
void setLights(bool red, bool yellow, bool green, bool walk) {
  digitalWrite(PIN_CAR_RED, red);
  digitalWrite(PIN_CAR_YELLOW, yellow);
  digitalWrite(PIN_CAR_GREEN, green);
  digitalWrite(PIN_WALK, walk);
}

void setBeep(bool on) {
  if (on == beepOn) return;      // only touch the timer on a change
  beepOn = on;
  if (on) tone(PIN_BUZZER, BEEP_HZ);
  else    noTone(PIN_BUZZER);
}

const char* stateName(State s) {
  switch (s) {
    case State::CarsGo:   return "CARS GO";
    case State::CarsSlow: return "CARS SLOW";
    case State::Walk:     return "WALK";
    case State::Clear:    return "CLEAR";
  }
  return "?";
}

void enterState(State s) {
  state = s;
  stateStart = millis();

  switch (s) {
    case State::CarsGo:   setLights(false, false, true,  false); break;
    case State::CarsSlow: setLights(false, true,  false, false); break;
    case State::Walk:     setLights(true,  false, false, true);
                          walkRequested = false;
                          break;
    case State::Clear:    setLights(true,  false, false, false);
                          setBeep(false);
                          break;
  }
  Serial.print(F("[state] "));
  Serial.println(stateName(s));
}

// Returns true once per press (on the falling edge, after debounce).
bool buttonPressed() {
  bool raw = digitalRead(PIN_BUTTON);
  if (raw != lastRawButton) {
    lastBounceMs = millis();
    lastRawButton = raw;
  }
  if (millis() - lastBounceMs > DEBOUNCE_MS && raw != stableButton) {
    stableButton = raw;
    return stableButton == LOW;
  }
  return false;
}

// ---------------- Setup & loop ----------------
void setup() {
  pinMode(PIN_CAR_RED, OUTPUT);
  pinMode(PIN_CAR_YELLOW, OUTPUT);
  pinMode(PIN_CAR_GREEN, OUTPUT);
  pinMode(PIN_WALK, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);

  Serial.begin(9600);
  enterState(State::CarsGo);
}

void loop() {
  if (buttonPressed() && state != State::Walk && !walkRequested) {
    walkRequested = true;
    Serial.println(F("[button] walk requested"));
  }

  unsigned long elapsed = millis() - stateStart;

  switch (state) {
    case State::CarsGo:
      if (walkRequested && elapsed >= MIN_GREEN_MS) enterState(State::CarsSlow);
      break;

    case State::CarsSlow:
      if (elapsed >= YELLOW_MS) enterState(State::Walk);
      break;

    case State::Walk:
      setBeep((elapsed / BEEP_MS) % 2 == 0);
      if (elapsed >= WALK_MS) enterState(State::Clear);
      break;

    case State::Clear:
      if (elapsed >= CLEAR_MS) enterState(State::CarsGo);
      break;
  }
}
