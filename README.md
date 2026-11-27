# Smart IoT Automation (Farm + Home)

Control a farm motor/pump and home appliances from your phone using ESP8266/ESP32 + relay modules over **MQTT** and **HTTP**. Includes soil-moisture auto mode.

## Structure
```
smart-iot-automation/
├── README.md
├── .gitignore
├── docs/wiring.md
└── firmware/
    ├── nodemcu_esp8266_farm_motor/     # Farm motor: MQTT + HTTP + auto mode
    ├── esp32_smart_home/               # 4 relays + DHT11
    └── arduino_uno_auto_irrigation/    # Offline auto irrigation
```

## Hardware
NodeMCU ESP8266 / ESP32 / Arduino Uno, relay module (5V), soil moisture sensor, DHT11, motor/pump, jumper wires, power supply. Wiring: [docs/wiring.md](docs/wiring.md).

## Setup
1. Install Arduino IDE, add ESP8266 and ESP32 board packages.
2. Install libraries: **PubSubClient**, **DHT sensor library** (Adafruit).
3. Open a sketch, edit the CONFIG block (WiFi name/password, unique `BASE` topic prefix).
4. Select board + port, upload, open Serial Monitor (115200) to see the IP.

## Turn ON / OFF

**Mobile app (MQTT)** - use *MQTT Dash* or *IoT MQTT Panel*, broker `broker.hivemq.com`, port `1883`:

| Action | Topic | Payload |
|---|---|---|
| Motor ON / OFF | `pranav_farm01/motor/set` | `ON` / `OFF` |
| Auto mode | `pranav_farm01/mode/set` | `AUTO` |
| Motor state | `pranav_farm01/motor/state` | (subscribe) |
| Soil value | `pranav_farm01/soil` | (subscribe) |
| Home relay 1-4 | `pranav_home01/relay1/set` ... | `ON` / `OFF` |

**HTTP (browser, same WiFi)** - replace `<IP>` with the board IP:
- Farm: `http://<IP>/motor/on`, `/motor/off`, `/auto`, `/status`
- Home: `http://<IP>/relay?id=1&state=1` (state `0` = off), `/status`

**Arduino Uno:** Serial Monitor (9600) - send `1` ON, `0` OFF, `A` AUTO.

## Tuning
Calibrate `DRY_LIMIT` / `WET_LIMIT`: read the sensor in dry air and in water, then pick values in between.

## Notes
- Relay modules are usually active-LOW; swap `RELAY_ON/RELAY_OFF` if yours is inverted.
- Public brokers are open to everyone: use a unique topic prefix, or run your own Mosquitto broker with a username/password.
- For remote access outside home WiFi, use MQTT (not HTTP port-forwarding).

## License
MIT
