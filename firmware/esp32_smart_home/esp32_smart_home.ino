/*
 * Smart Home - ESP32 (4-channel relay + DHT11)
 * Control: MQTT + HTTP
 * Libraries: PubSubClient, DHT sensor library (Adafruit)
 */
#include <WiFi.h>
#include <WebServer.h>
#include <PubSubClient.h>
#include <DHT.h>

// ---------- CONFIG (edit these) ----------
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
const char* MQTT_HOST = "broker.hivemq.com";
const int   MQTT_PORT = 1883;
const String BASE = "pranav_home01/";          // make this UNIQUE on public brokers

const int RELAY_PINS[4] = {23, 22, 21, 19};    // light, fan, socket, spare
#define RELAY_ON  LOW
#define RELAY_OFF HIGH
#define DHT_PIN   4
// -----------------------------------------

DHT dht(DHT_PIN, DHT11);
WiFiClient net;
PubSubClient mqtt(net);
WebServer server(80);
bool state[4] = {false, false, false, false};
unsigned long lastPub = 0;

void setRelay(int i, bool on) {
  if (i < 0 || i > 3) return;
  state[i] = on;
  digitalWrite(RELAY_PINS[i], on ? RELAY_ON : RELAY_OFF);
  mqtt.publish((BASE + "relay" + String(i + 1) + "/state").c_str(), on ? "ON" : "OFF", true);
}

void onMessage(char* topic, byte* payload, unsigned int len) {
  String msg; for (unsigned int i = 0; i < len; i++) msg += (char)payload[i];
  msg.toUpperCase();
  for (int i = 0; i < 4; i++)
    if (String(topic) == BASE + "relay" + String(i + 1) + "/set") setRelay(i, msg == "ON");
}

void reconnect() {
  if (mqtt.connected()) return;
  if (mqtt.connect(("home-" + String((uint32_t)ESP.getEfuseMac(), HEX)).c_str()))
    for (int i = 0; i < 4; i++) mqtt.subscribe((BASE + "relay" + String(i + 1) + "/set").c_str());
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) { pinMode(RELAY_PINS[i], OUTPUT); digitalWrite(RELAY_PINS[i], RELAY_OFF); }
  dht.begin();
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nIP: " + WiFi.localIP().toString());
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(onMessage);

  // HTTP: /relay?id=1&state=1
  server.on("/relay", [] {
    int id = server.arg("id").toInt() - 1;
    setRelay(id, server.arg("state") == "1");
    server.send(200, "text/plain", "OK");
  });
  server.on("/status", [] {
    String j = "{\"relays\":[";
    for (int i = 0; i < 4; i++) j += String(state[i]) + (i < 3 ? "," : "");
    j += "],\"temp\":" + String(dht.readTemperature()) + ",\"hum\":" + String(dht.readHumidity()) + "}";
    server.send(200, "application/json", j);
  });
  server.begin();
}

void loop() {
  server.handleClient();
  reconnect();
  mqtt.loop();
  if (millis() - lastPub > 15000) {
    lastPub = millis();
    float t = dht.readTemperature(), h = dht.readHumidity();
    if (!isnan(t)) mqtt.publish((BASE + "temp").c_str(), String(t).c_str());
    if (!isnan(h)) mqtt.publish((BASE + "humidity").c_str(), String(h).c_str());
  }
}
