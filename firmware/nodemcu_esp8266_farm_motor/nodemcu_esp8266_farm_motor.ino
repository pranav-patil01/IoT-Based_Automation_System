/*
 * Farm Motor Control - NodeMCU (ESP8266)
 * Control: MQTT + HTTP | Sensor: soil moisture (A0) | Output: relay (D1)
 * Libraries: PubSubClient (Nick O'Leary)
 */
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <PubSubClient.h>

// ---------- CONFIG (edit these) ----------
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
const char* MQTT_HOST = "broker.hivemq.com";   // or your own broker
const int   MQTT_PORT = 1883;
#define BASE "pranav_farm01/"                  // make this UNIQUE on public brokers

#define RELAY_PIN   D1
#define SOIL_PIN    A0
#define RELAY_ON    LOW      // most relay modules are active-LOW
#define RELAY_OFF   HIGH
const int DRY_LIMIT = 600;   // analog value above this = dry soil
const int WET_LIMIT = 450;   // below this = wet enough
// -----------------------------------------

WiFiClient espClient;
PubSubClient mqtt(espClient);
ESP8266WebServer server(80);

bool motorOn = false;
bool autoMode = false;
unsigned long lastPub = 0;

void setMotor(bool on) {
  motorOn = on;
  digitalWrite(RELAY_PIN, on ? RELAY_ON : RELAY_OFF);
  mqtt.publish(BASE "motor/state", on ? "ON" : "OFF", true);
}

void onMessage(char* topic, byte* payload, unsigned int len) {
  String msg; for (unsigned int i = 0; i < len; i++) msg += (char)payload[i];
  msg.toUpperCase();
  String t = topic;
  if (t == BASE "motor/set")      { autoMode = false; setMotor(msg == "ON"); }
  else if (t == BASE "mode/set")  { autoMode = (msg == "AUTO"); }
}

void reconnect() {
  if (mqtt.connected()) return;
  String id = "farm-" + String(ESP.getChipId(), HEX);
  if (mqtt.connect(id.c_str())) {
    mqtt.subscribe(BASE "motor/set");
    mqtt.subscribe(BASE "mode/set");
    mqtt.publish(BASE "motor/state", motorOn ? "ON" : "OFF", true);
  }
}

void setupHttp() {
  server.on("/motor/on",  [] { autoMode = false; setMotor(true);  server.send(200, "text/plain", "Motor ON"); });
  server.on("/motor/off", [] { autoMode = false; setMotor(false); server.send(200, "text/plain", "Motor OFF"); });
  server.on("/auto",      [] { autoMode = true;  server.send(200, "text/plain", "AUTO mode"); });
  server.on("/status", [] {
    String j = "{\"motor\":\"" + String(motorOn ? "ON" : "OFF") + "\",\"auto\":" + (autoMode ? "true" : "false") +
               ",\"soil\":" + analogRead(SOIL_PIN) + "}";
    server.send(200, "application/json", j);
  });
  server.begin();
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nIP: " + WiFi.localIP().toString());
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(onMessage);
  setupHttp();
}

void loop() {
  server.handleClient();
  reconnect();
  mqtt.loop();

  if (millis() - lastPub > 10000) {            // every 10 s
    lastPub = millis();
    int soil = analogRead(SOIL_PIN);
    mqtt.publish(BASE "soil", String(soil).c_str());
    if (autoMode) {
      if (soil > DRY_LIMIT && !motorOn) setMotor(true);
      else if (soil < WET_LIMIT && motorOn) setMotor(false);
    }
  }
}
