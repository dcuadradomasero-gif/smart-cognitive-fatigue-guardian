// Node 1 inference code as run in the Wokwi simulator
// https://wokwi.com/projects/483585492022714369
// Wokwi has no UNO R4, DHT11 or microphone module, so the simulation uses
// an Arduino Uno, a DHT22 and a potentiometer on A1. WiFi is left out.

#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT22   // DHT11 on the real board
#define LDR_PIN A0
#define SOUND_PIN A1
#define GREEN_LED 8
#define RED_LED 9

DHT dht(DHTPIN, DHTTYPE);

const float W_TEMP  = 0.40;
const float W_HUM   = 0.20;
const float W_LIGHT = 0.25;
const float W_SOUND = 0.15;

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
}

int runEdgeAIInference(float temp, float hum, int light, int sound) {
  float riskScore = 0.0;
  if (temp > 27.0 || temp < 17.0) riskScore += W_TEMP * 2.0;
  else if (temp > 25.0) riskScore += W_TEMP * 1.0;
  if (hum > 70.0 || hum < 30.0) riskScore += W_HUM * 2.0;
  else if (hum > 62.0) riskScore += W_HUM * 1.0;
  if (light >= 252) riskScore += W_LIGHT * 2.0;
  else if (light >= 248) riskScore += W_LIGHT * 1.0;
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
  if (isnan(temp)) temp = 22.0;
  if (isnan(hum)) hum = 50.0;

  int state = runEdgeAIInference(temp, hum, light, sound);
  digitalWrite(GREEN_LED, state == 0 ? HIGH : LOW);
  digitalWrite(RED_LED, state == 0 ? LOW : HIGH);

  Serial.println(String(temp, 1) + "," + String(hum, 1) + "," +
                 String(light) + "," + String(sound) + "," + String(state));
  delay(5000);
}
