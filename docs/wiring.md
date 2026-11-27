# Wiring

| Board | Part | Pin |
|---|---|---|
| NodeMCU ESP8266 | Relay IN | D1 |
| NodeMCU ESP8266 | Soil sensor AO | A0 |
| ESP32 | Relay 1-4 IN | GPIO 23, 22, 21, 19 |
| ESP32 | DHT11 data | GPIO 4 |
| Arduino Uno | Relay IN | D7 |
| Arduino Uno | Soil sensor AO | A0 |

- Relay VCC -> 5V (VIN on NodeMCU), GND -> GND (common ground with the board).
- Motor/pump goes through relay **COM** and **NO** terminals.
- Mains/high-voltage wiring: use an enclosure and proper insulation, or get an electrician.
