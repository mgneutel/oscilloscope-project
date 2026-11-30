// Oscilloscope Project - Arduino UNO firmware (115200 bps)
// Analog input A0: signal acquisition (10-bit -> 8-bit)
// Analog input A1: threshold potentiometer (0..255 every 250 ms)
// Digital pins 2..5: LEDs (manual control via 'f'..'i' + '0'/'1')

const int SIGNAL_PIN = A0;
const int THRESHOLD_PIN = A1;
const int LED_PINS[4] = {2, 3, 4, 5};

unsigned long sampleIntervalMs = 0; // 0 = stopped
unsigned long lastSampleMs = 0;
unsigned long lastThresholdMs = 0;

char pendingCmd = 0;

void setLedState(char ledCode, char stateCode) {
  int idx = -1;
  if (ledCode == 'f') idx = 0;
  else if (ledCode == 'g') idx = 1;
  else if (ledCode == 'h') idx = 2;
  else if (ledCode == 'i') idx = 3;

  if (idx != -1 && (stateCode == '0' || stateCode == '1')) {
    digitalWrite(LED_PINS[idx], stateCode == '1' ? HIGH : LOW);
  }
}

void handleCommandChar(char ch) {
  if (pendingCmd != 0) {
    setLedState(pendingCmd, ch);
    pendingCmd = 0;
    return;
  }

  switch (ch) {
    case 'a': // 2 S/s -> 500 ms
      sampleIntervalMs = 500;
      break;
    case 'b': // 100 S/s -> 10 ms
      sampleIntervalMs = 10;
      break;
    case 'c': // 500 S/s -> 2 ms
      sampleIntervalMs = 2;
      break;
    case 'd': // 1000 S/s -> 1 ms
      sampleIntervalMs = 1;
      break;
    case 'e': // stop acquisition
      sampleIntervalMs = 0;
      break;
    case 'f':
    case 'g':
    case 'h':
    case 'i':
      pendingCmd = ch;
      break;
    default:
      break;
  }
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }
}

void loop() {
  while (Serial.available() > 0) {
    char ch = (char)Serial.read();
    handleCommandChar(ch);
  }

  unsigned long now = millis();

  // Read threshold potentiometer every 250 ms (4 S/s)
  if (now - lastThresholdMs >= 250) {
    lastThresholdMs = now;
    uint8_t threshold8 = (uint8_t)(analogRead(THRESHOLD_PIN) >> 2);
    Serial.print("T:");
    Serial.println(threshold8);
  }

  // Acquire signal on A0 according to selected sampling rate
  if (sampleIntervalMs > 0 && (now - lastSampleMs >= sampleIntervalMs)) {
    lastSampleMs = now;
    uint8_t sample8 = (uint8_t)(analogRead(SIGNAL_PIN) >> 2);
    Serial.println(sample8);
  }
}
