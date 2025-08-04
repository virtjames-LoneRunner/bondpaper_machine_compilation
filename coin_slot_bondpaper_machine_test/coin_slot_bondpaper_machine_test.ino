const int COIN_PULSE_PIN = 2;  // Connected to Allan coin slot signal output

// Timing
volatile unsigned long lastPulseTime = 0;
volatile unsigned long pulseCount = 0;
const unsigned long coinDetectionTimeout = 200; // milliseconds
const unsigned long debounceTime = 20;          // debounce in ms (shorter for medium speed)

// Coin pulse mapping
const int COIN1_PULSES = 1;   // ₱1
const int COIN5_PULSES = 3;   // ₱5
const int COIN10_PULSES = 6;  // ₱10
const int COIN20_PULSES = 9;  // ₱20

// Coin values
const int COIN1_VALUE = 1;
const int COIN5_VALUE = 5;
const int COIN10_VALUE = 10;
const int COIN20_VALUE = 20;

// State
volatile bool coinDetectionActive = false;
volatile int totalValue = 0;
String serialCommand = "";

// ISR for detecting coin pulses
void coinPulseISR() {
  unsigned long now = millis();
  if (now - lastPulseTime > debounceTime) {
    pulseCount++;
    lastPulseTime = now;
    coinDetectionActive = true;
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(COIN_PULSE_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(COIN_PULSE_PIN), coinPulseISR, FALLING);
}

void loop() {
  // Coin detection timeout
  if (coinDetectionActive && (millis() - lastPulseTime > coinDetectionTimeout)) {
    processCoin(pulseCount);
    pulseCount = 0;
    coinDetectionActive = false;
  }

  // Serial command listener
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n') {
      processCommand(serialCommand);
      serialCommand = "";
    } else {
      serialCommand += c;
    }
  }
}

void processCoin(int count) {
  int value = 0;
  switch (count) {
    case COIN1_PULSES:
      value = COIN1_VALUE;
      break;
    case COIN5_PULSES:
      value = COIN5_VALUE;
      break;
    case COIN10_PULSES:
      value = COIN10_VALUE;
      break;
    case COIN20_PULSES:
      value = COIN20_VALUE;
      break;
    default:
      value = 0;
  }

  totalValue += value;
  Serial.println(value);  // Send the last coin value
}

void processCommand(String command) {
  command.trim();
  if (command == "get") {
    Serial.println(totalValue);
  } else if (command == "reset") {
    totalValue = 0;
    Serial.println(0);
  }
}
