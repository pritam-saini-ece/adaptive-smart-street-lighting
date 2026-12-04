// Adaptive Smart Street Lighting System
// LDR module on A0, PIR on D2, MOSFET gate on D9 (via 220 ohm)
// This LDR module reads HIGH in the dark, so readLdr() flips it:
// after the flip, high = bright and low = dark.

const uint8_t PIN_LDR = A0;
const uint8_t PIN_PIR = 2;
const uint8_t PIN_LED = 9;

const int DARK_BELOW   = 350;   // below this -> night
const int BRIGHT_ABOVE = 450;   // above this -> day
const int LEVEL_DIM    = 64;    // about 25 % brightness
const int LEVEL_FULL   = 255;   // 100 % brightness

const unsigned long HOLD_MS   = 10000UL;  // full brightness after last motion
const unsigned long WARMUP_MS = 60000UL;  // PIR settling time at power-up
const unsigned long RAMP_MS   = 10;       // one brightness step every 10 ms
const int RAMP_STEP = 5;

enum Mode { DAY, NIGHT_DIM, NIGHT_FULL };
Mode mode = DAY;

unsigned long lastMotion = 0;
unsigned long lastRamp   = 0;
int level = 0;

int readLdr() {
  long sum = 0;
  for (int i = 0; i < 8; i++) {
    sum += analogRead(PIN_LDR);
  }
  return 1023 - (sum / 8);   // flipped: high = bright, low = dark
}

const char* modeName(Mode m) {
  if (m == DAY) return "DAY";
  if (m == NIGHT_DIM) return "NIGHT_DIM";
  return "NIGHT_FULL";
}

void setup() {
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_LED, OUTPUT);
  analogWrite(PIN_LED, 0);
  Serial.begin(9600);
  Serial.println("Smart street light started. PIR warming up for 60 s...");
}

void loop() {
  unsigned long now = millis();
  int ldr = readLdr();
  bool motion = (now >= WARMUP_MS) && (digitalRead(PIN_PIR) == HIGH);
  if (motion) lastMotion = now;

  Mode next = mode;
  if (mode == DAY) {
    if (ldr < DARK_BELOW) next = NIGHT_DIM;
  } else if (ldr > BRIGHT_ABOVE) {
    next = DAY;
  } else if (mode == NIGHT_DIM) {
    if (motion) next = NIGHT_FULL;
  } else {  // NIGHT_FULL
    if (now - lastMotion >= HOLD_MS) next = NIGHT_DIM;
  }

  if (next != mode) {
    mode = next;
    Serial.print(now / 1000UL);
    Serial.print(" s LDR=");
    Serial.print(ldr);
    Serial.print(" mode=");
    Serial.println(modeName(mode));
  }

  int target = (mode == DAY) ? 0 : (mode == NIGHT_DIM ? LEVEL_DIM : LEVEL_FULL);
  if (now - lastRamp >= RAMP_MS) {
    lastRamp = now;
    if (level < target) level = min(target, level + RAMP_STEP);
    else if (level > target) level = max(target, level - RAMP_STEP);
    analogWrite(PIN_LED, level);
  }
}
