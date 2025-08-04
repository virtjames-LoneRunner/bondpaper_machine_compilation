const int COIN_PULSE_PIN = 2;  

// Timing variables
volatile unsigned long lastPulseTime = 0;
volatile unsigned long pulseCount = 0;
unsigned long coinDetectionTimeout = 500;  // Time window to count pulses (ms)

const int COIN1_PULSES = 5;
const int COIN2_PULSES = 6;
const int COIN3_PULSES = 7;
const int COIN4_PULSES = 8;

// Coin Values
int coin1Value = 1;
int coin2Value = 5;
int coin3Value = 10;
int coin4Value = 20;

// State variables
volatile bool coinDetectionActive = false;
String serialCommand = "";

volatile int totalValue = 0;

// Interrupt Service Routine for coin pulse detection
void coinPulseISR() {
  // Debounce
  if (millis() - lastPulseTime > 50) {  // 50ms debounce time
    pulseCount++;
    lastPulseTime = millis();
    coinDetectionActive = true;
  }
}


void setup() {
  Serial.begin(9600);
  pinMode(COIN_PULSE_PIN, INPUT);
  // Attach interrupt for pulse detection
  attachInterrupt(digitalPinToInterrupt(COIN_PULSE_PIN), coinPulseISR, FALLING);
}

void loop() {
  // Check if coin detection is active and if the timeout has elapsed
  if (coinDetectionActive && (millis() - lastPulseTime > coinDetectionTimeout)) {
    // Process the detected coin based on pulse count
    processCoin();
    // Reset the coin detection state
    coinDetectionActive = false;
    pulseCount = 0;
  }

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

void processCoin() {
  // Determine which coin was inserted based on pulse count
  switch (pulseCount) {
    case (COIN1_PULSES):
      Serial.println(coin1Value);         // Remove
      totalValue += coin1Value;
      break;
    case (COIN2_PULSES):
      Serial.println(coin2Value);         // Remove
      totalValue += coin2Value;
      break;
    case (COIN3_PULSES):
      Serial.println(coin3Value);         // Remove
      totalValue += coin3Value;
      break;
    case (COIN4_PULSES):
      Serial.println(coin4Value);         // Remove
      totalValue += coin4Value;
      break;
    default:
      Serial.println(0);                  // Remove
      totalValue += 0;
  }
}

void processCommand(String command) {
  command.trim();
  if (command == "get") {
    Serial.println(totalValue);
  }
  else if (command == "reset") {
    totalValue = 0;
    Serial.println(0);
  }
}
