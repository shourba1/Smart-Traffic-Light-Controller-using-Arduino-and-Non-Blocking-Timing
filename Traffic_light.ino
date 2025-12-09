// =============================
// Traffic Light Control System
// Modular, State-Based, Non-Blocking
// =============================

// -------- LED Pins --------
const int GREEN_LED_PIN  = A3;
const int YELLOW_LED_PIN = A4;
const int RED_LED_PIN    = A5;

// -------- Button Pin --------
const int BUTTON_PIN = 7;      // Connected to GND (INPUT_PULLUP)

// -------- Adjustable Timing Constants --------
const unsigned long GREEN_TIME        = 5000; // 5 sec
const unsigned long YELLOW_TIME       = 2000; // 2 sec
const unsigned long RED_TIME_NORMAL   = 5000; // 5 sec
const unsigned long RED_TIME_EXTENDED = 8000; // 8 sec if button is pressed

// -------- State Definitions --------
enum TrafficState {
  STATE_GREEN,
  STATE_YELLOW,
  STATE_RED
};

TrafficState currentState = STATE_GREEN;

// -------- Variables for Timing --------
unsigned long previousMillis = 0;
unsigned long currentDuration = GREEN_TIME;

// -------- Pedestrian Request Flag --------
bool pedestrianRequest = false;


// =============================
// Function: updateLights()
// Controls LED ON/OFF depending on the current state
// =============================
void updateLights() {
  switch (currentState) {

    case STATE_GREEN:
      digitalWrite(GREEN_LED_PIN,  HIGH);
      digitalWrite(YELLOW_LED_PIN, LOW);
      digitalWrite(RED_LED_PIN,    LOW);
      break;

    case STATE_YELLOW:
      digitalWrite(GREEN_LED_PIN,  LOW);
      digitalWrite(YELLOW_LED_PIN, HIGH);
      digitalWrite(RED_LED_PIN,    LOW);
      break;

    case STATE_RED:
      digitalWrite(GREEN_LED_PIN,  LOW);
      digitalWrite(YELLOW_LED_PIN, LOW);
      digitalWrite(RED_LED_PIN,    HIGH);
      break;
  }
}


// =============================
// Setup
// =============================
void setup() {
  pinMode(GREEN_LED_PIN,  OUTPUT);
  pinMode(YELLOW_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN,    OUTPUT);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  previousMillis = millis();
  updateLights();
}


// =============================
// Loop (Non-Blocking State Machine)
// =============================
void loop() {
  unsigned long now = millis();

  // ---- Check pedestrian button ----
  if (digitalRead(BUTTON_PIN) == LOW) {
    pedestrianRequest = true;
  }

  // ---- Determine duration for current state ----
  switch (currentState) {
    case STATE_GREEN:
      currentDuration = GREEN_TIME;
      break;

    case STATE_YELLOW:
      currentDuration = YELLOW_TIME;
      break;

    case STATE_RED:
      currentDuration = pedestrianRequest ? RED_TIME_EXTENDED : RED_TIME_NORMAL;
      break;
  }

  // ---- Transition to next state based on time ----
  if (now - previousMillis >= currentDuration) {
    previousMillis = now;

    if (currentState == STATE_GREEN) {
      currentState = STATE_YELLOW;
    } 
    else if (currentState == STATE_YELLOW) {
      currentState = STATE_RED;
    } 
    else if (currentState == STATE_RED) {
      currentState = STATE_GREEN;
      pedestrianRequest = false;   // reset request after red is finished
    }

    updateLights();   // Update LEDs for the new state
  }
}