/*
 * Standalone Auto Irrigation - Arduino Uno/Nano (no WiFi needed)
 * Soil moisture on A0 -> relay on D7. Serial commands: 1 = ON, 0 = OFF, A = AUTO
 */
#define SOIL_PIN   A0
#define RELAY_PIN  7
#define RELAY_ON   LOW
#define RELAY_OFF  HIGH
const int DRY_LIMIT = 600;   // higher = drier
const int WET_LIMIT = 450;

bool autoMode = true;

void motor(bool on) { digitalWrite(RELAY_PIN, on ? RELAY_ON : RELAY_OFF); }

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN, OUTPUT);
  motor(false);
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == '1') { autoMode = false; motor(true); }
    else if (c == '0') { autoMode = false; motor(false); }
    else if (c == 'A') autoMode = true;
  }
  int soil = analogRead(SOIL_PIN);
  if (autoMode) {
    if (soil > DRY_LIMIT) motor(true);
    else if (soil < WET_LIMIT) motor(false);
  }
  Serial.println(soil);
  delay(1000);
}
