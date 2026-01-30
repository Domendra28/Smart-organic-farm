#define RELAY_PIN D1

bool relayState = false;
String buffer = "";
unsigned long lastRingTime = 0;
int ringCount = 0;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(LED_BUILTIN, HIGH); // OFF
  digitalWrite(RELAY_PIN, LOW);    // OFF (adjust if active LOW)

  Serial.begin(115200);
  Serial.swap();   // GSM on D7/D8

  delay(12000);    // SIM800L boot

  Serial.println("AT");
  delay(300);
  Serial.println("ATE0");
  delay(300);
}

void loop() {
  yield();

  while (Serial.available()) {
    char c = Serial.read();
    buffer += c;

    // Detect RING
    if (buffer.indexOf("RING") != -1) {
      unsigned long now = millis();

      if (now - lastRingTime > 1500) {  // debounce
        ringCount++;
        lastRingTime = now;
      }

      buffer = "";
    }

    // If 2 rings detected → toggle
    if (ringCount >= 2) {
      relayState = !relayState;

      digitalWrite(RELAY_PIN, relayState ? HIGH : LOW);
      digitalWrite(LED_BUILTIN, relayState ? LOW : HIGH);

      Serial.println("ATH"); // hang up

      ringCount = 0;
    }

    if (buffer.length() > 300) buffer = "";
  }
}
