/*
 * Automatic Traffic Control System (4-way, model scale), Arduino Uno
 * One IR sensor per road detects waiting vehicles. Empty roads are skipped,
 * and a busy road keeps green longer, up to a limit.
 */

const int ROADS = 4;

// Pins per road: North, East, South, West
const int RED_PIN[ROADS]    = {2, 5, 8, 11};
const int YELLOW_PIN[ROADS] = {3, 6, 9, 12};
const int GREEN_PIN[ROADS]  = {4, 7, 10, 13};
const int SENSOR_PIN[ROADS] = {A0, A1, A2, A3};
const char* const NAME[ROADS] = {"North", "East", "South", "West"};

const int DETECTED = LOW;   // most IR obstacle modules output LOW on detection

// Timings in milliseconds
const unsigned long MIN_GREEN   = 5000;
const unsigned long MAX_GREEN   = 20000;
const unsigned long GAP_TIME    = 2000;  // no vehicle this long = road is clear
const unsigned long YELLOW_TIME = 2000;
const unsigned long ALL_RED     = 1000;

enum Phase { GREEN, YELLOW, CLEARANCE };
Phase phase = CLEARANCE;    // start with every road red
int current = ROADS - 1;    // so that North is checked first
int nextRoad = 0;
unsigned long phaseStart = 0;
unsigned long lastSeen = 0;

bool vehicleAt(int road) {
  return digitalRead(SENSOR_PIN[road]) == DETECTED;
}

// Next road after the current one with a waiting vehicle, or -1 if none
int findWaitingRoad() {
  for (int i = 1; i < ROADS; i++) {
    int road = (current + i) % ROADS;
    if (vehicleAt(road)) return road;
  }
  return -1;
}

// Light one colour on the active road; all other roads show red
void showLights(int active, Phase p) {
  for (int r = 0; r < ROADS; r++) {
    bool green  = (r == active && p == GREEN);
    bool yellow = (r == active && p == YELLOW);
    digitalWrite(GREEN_PIN[r],  green  ? HIGH : LOW);
    digitalWrite(YELLOW_PIN[r], yellow ? HIGH : LOW);
    digitalWrite(RED_PIN[r],    (green || yellow) ? LOW : HIGH);
  }
}

void enterPhase(Phase p) {
  phase = p;
  phaseStart = millis();
  showLights(current, phase);
}

void setup() {
  for (int r = 0; r < ROADS; r++) {
    pinMode(RED_PIN[r], OUTPUT);
    pinMode(YELLOW_PIN[r], OUTPUT);
    pinMode(GREEN_PIN[r], OUTPUT);
    pinMode(SENSOR_PIN[r], INPUT_PULLUP);
  }
  Serial.begin(9600);
  enterPhase(CLEARANCE);
}

void loop() {
  unsigned long now = millis();
  unsigned long elapsed = now - phaseStart;

  if (phase == GREEN) {
    if (vehicleAt(current)) lastSeen = now;

    int waiting = findWaitingRoad();
    bool roadClear = (now - lastSeen >= GAP_TIME);
    // Change only if another road needs it
    if (waiting >= 0 && elapsed >= MIN_GREEN && (roadClear || elapsed >= MAX_GREEN)) {
      nextRoad = waiting;
      enterPhase(YELLOW);
    }
  } else if (phase == YELLOW) {
    if (elapsed >= YELLOW_TIME) enterPhase(CLEARANCE);
  } else if (elapsed >= ALL_RED) {
    current = nextRoad;
    lastSeen = now;
    enterPhase(GREEN);
    Serial.print("Green: ");
    Serial.println(NAME[current]);
  }
}
