# Smart Study and Cognitive Fatigue Guardian
 
COM6017M Internet of Things, York St John University. Author: Daniel Cuadrado Masero.

A two-node IoT system that watches the conditions of a study space and warns the student when the room is likely to cause cognitive fatigue. Node 1 reads temperature, humidity, light and sound, runs a weighted inference model on the board and switches a green or red LED. It sends each reading to Node 2 over WiFi UDP. Node 2 uploads the data to ThingSpeak, where a MATLAB visualisation plots it.

## Repository contents

| Folder | What it holds |
|---|---|
| `node1_edge_ai/` | Arduino sketch for Node 1: sensors, Edge AI inference, LEDs, UDP broadcast |
| `node2_gateway/` | Arduino sketch for Node 2: UDP listener, CSV parser, ThingSpeak upload |
| `matlab/` | MATLAB script used for the ThingSpeak visualisation |
| `simulation/` | Node 1 code as run in Wokwi |
| `analysis/` | Python script that recomputes the risk score for every stored sample |
| `data/` | ThingSpeak export of the 213 samples analysed in the report |

## Hardware

- 2 × Arduino UNO R4 WiFi
- DHT11 temperature and humidity sensor on D2
- LDR light module on A0
- Analogue microphone module on A1
- Green LED on D8 and red LED on D9, each with a 1 kΩ resistor to GND

## Edge AI model

Every 5 seconds Node 1 computes

R = 0.40·s_temp + 0.20·s_hum + 0.25·s_light + 0.15·s_sound, with each s equal to 0, 1 or 2.

| Factor | s = 0 | s = 1 | s = 2 |
|---|---|---|---|
| Temperature | 17–25 °C | 25–27 °C | above 27 °C or below 17 °C |
| Humidity | 30–62% | 62–70% | above 70% or below 30% |
| Light (ADC) | below 248 | 248–251 | 252 or more |
| Sound (ADC) | 400 or less | 401–600 | above 600 |

State 0 (R < 0.5) turns the green LED on. States 1 (0.5 ≤ R < 1.1) and 2 (R ≥ 1.1) turn the red LED on.

## Setup

1. Install the Arduino IDE and the **Arduino UNO R4 Boards** package.
2. Install the libraries **DHT sensor library** (Adafruit) and **ThingSpeak** (MathWorks) from the Library Manager.
3. In each sketch folder, copy `arduino_secrets.example.h` to `arduino_secrets.h` and fill in your WiFi details. For Node 2, also add your ThingSpeak channel ID and Write API key.
4. Upload `node1_edge_ai` to the board with the sensors and `node2_gateway` to the second board. Both must be on the same 2.4 GHz WiFi network.

## Links

- ThingSpeak channel (public): https://thingspeak.mathworks.com/channels/3600309
- Wokwi simulation: https://wokwi.com/projects/483585492022714369
- Video demonstration: [ADD LINK]

## Security note

Credentials are kept in `arduino_secrets.h`, which is excluded by `.gitignore`. The Write API key used during development has been regenerated.
