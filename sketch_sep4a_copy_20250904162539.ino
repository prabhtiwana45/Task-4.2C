const byte BUTTON_PIN = 2;
const byte LIGHT_PIN  = 3;
const byte LED1_PIN   = LED_BUILTIN; // D13
const byte LED2_PIN   = 12;

volatile bool led1State = false;
volatile bool led2State = false;

volatile bool logButtonEvent = false;
volatile bool logLightEvent  = false;

volatile unsigned long lastBtnMs   = 0;
volatile unsigned long lastLightMs = 0;
const unsigned long DEBOUNCE_MS = 150;

void isrButton() {
  unsigned long now = millis();
  if (now - lastBtnMs >= DEBOUNCE_MS) {
    led1State = !led1State;
    digitalWrite(LED1_PIN, led1State ? HIGH : LOW);
    logButtonEvent = true;   // Only for Serial print in loop()
    lastBtnMs = now;
  }
}

void isrLight() {
  unsigned long now = millis();
  if (now - lastLightMs >= DEBOUNCE_MS) {
    led2State = !led2State;
    digitalWrite(LED2_PIN, led2State ? HIGH : LOW);
    logLightEvent = true;    // Only for Serial print in loop()
    lastLightMs = now;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);

  pinMode(BUTTON_PIN, INPUT_PULLUP);   // Button to GND
  pinMode(LIGHT_PIN, INPUT);           // LM393 DO drives this HIGH/LOW

  // Attach interrupts. Nano 33 IoT supports interrupts on any digital pin.
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), isrButton, FALLING);
  attachInterrupt(digitalPinToInterrupt(LIGHT_PIN),  isrLight,  CHANGE);

  Serial.println("Task 4.2C started. Button on D2, Light DO on D3.");
}

void loop() {
  // Only logging here—no sensor polling.
  if (logButtonEvent) {
    logButtonEvent = false;
    Serial.print("Button interrupt @ ");
    Serial.print(millis());
    Serial.print(" ms. LED1 is now ");
    Serial.println(led1State ? "ON" : "OFF");
  }

  if (logLightEvent) {
    logLightEvent = false;
    Serial.print("Light interrupt @ ");
    Serial.print(millis());
    Serial.print(" ms. LED2 is now ");
    Serial.println(led2State ? "ON" : "OFF");
  }
}
