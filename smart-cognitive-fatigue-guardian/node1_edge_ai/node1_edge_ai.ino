// Smart Study and Cognitive Fatigue Guardian
// Node 1: sensing, Edge AI inference and local LED feedback
// Board: Arduino UNO R4 WiFi
//
// Copy arduino_secrets.example.h to arduino_secrets.h and fill in your WiFi details.
// arduino_secrets.h is listed in .gitignore and is never uploaded.

#include <DHT.h>
#include <WiFiS3.h>
#include <WiFiUdp.h>
#include "arduino_secrets.h"

const char ssid[] = SECRET_SSID;
const char pass[] = SECRET_PASS;

// Hardware pins
#define DHTPIN 2
#define DHTTYPE DHT11
#define LDR_PIN A0
#define SOUND_PIN A1
#define GREEN_LED 8
#define RED_LED 9

DHT dht(DHTPIN, DHTTYPE);
WiFiUDP Udp;
IPAddress broadcastIP(255, 255, 255, 255);
const unsigned int m2mPort = 4210;

// Edge AI model weights
const float W_TEMP  = 0.40;
const float W_HUM   = 0.20;
const float W_LIGHT = 0.25;
const float W_SOUND = 0.15;

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(LDR_PIN, INPUT);
  pinMode(SOUND_PIN, INPUT);

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  Udp.begin(m2mPort);
  Serial.println("Node 1 WiFi ready");
}

// Weighted risk score -> fatigue state 0, 1 or 2
int runEdgeAIInference(float temp, float hum, int light, int sound) {
  float riskScore = 0.0;

  // Temperature
  if (temp > 27.0 || temp < 17.0) riskScore += W_TEMP * 2.0;
  else if (temp > 25.0) riskScore += W_TEMP * 1.0;

  // Humidity
  if (hum > 70.0 || hum < 30.0) riskScore += W_HUM * 2.0;
  else if (hum > 62.0) riskScore += W_HUM * 1.0;

  // Light (inverted LDR module: about 241 in room light, 253-255 when covered)
  if (light >= 252) riskScore += W_LIGHT * 2.0;
  else if (light >= 248) riskScore += W_LIGHT * 1.0;

  // Sound
  if (sound > 600) riskScore += W_SOUND * 2.0;
  else if (sound > 400) riskScore += W_SOUND * 1.0;

  if (riskScore >= 1.1) return 2;
  else if (riskScore >= 0.5) return 1;
  else return 0;
}

void loop() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  int light = analogRead(LDR_PIN);
  int sound = analogRead(SOUND_PIN);

  // Safe defaults if the DHT11 returns no value
  if (isnan(temp)) temp = 22.0;
  if (isnan(hum)) hum = 50.0;

  int aiFatigueState = runEdgeAIInference(temp, hum, light, sound);

  // Local feedback straight away, no cloud needed
  if (aiFatigueState == 0) {
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
  } else {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
  }

  // CSV payload to Node 2 over WiFi UDP: temp,hum,light,sound,state
  String payload = String(temp, 1) + "," + String(hum, 1) + "," +
                   String(light) + "," + String(sound) + "," + String(aiFatigueState);

  Udp.beginPacket(broadcastIP, m2mPort);
  Udp.print(payload);
  Udp.endPacket();

  Serial.println("WiFi M2M sent -> " + payload);
  delay(5000);
}
