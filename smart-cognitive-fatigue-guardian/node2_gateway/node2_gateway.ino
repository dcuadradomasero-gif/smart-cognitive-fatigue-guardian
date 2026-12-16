// Smart Study and Cognitive Fatigue Guardian
// Node 2: M2M gateway and ThingSpeak cloud bridge
// Board: Arduino UNO R4 WiFi
//
// Copy arduino_secrets.example.h to arduino_secrets.h and fill in your details.
// arduino_secrets.h is listed in .gitignore and is never uploaded.

#include <WiFiS3.h>
#include <WiFiUdp.h>
#include "ThingSpeak.h"
#include "arduino_secrets.h"

const char ssid[] = SECRET_SSID;
const char pass[] = SECRET_PASS;

unsigned long myChannelNumber = SECRET_CH_ID;
const char * myWriteAPIKey = SECRET_WRITE_APIKEY;

WiFiClient client;
WiFiUDP Udp;
const unsigned int m2mPort = 4210;
char packetBuffer[255];

// Non-blocking timer: at least 16 s between uploads (ThingSpeak free limit is 15 s)
unsigned long lastCloudUpload = 0;
const unsigned long uploadInterval = 16000;

void setup() {
  Serial.begin(9600);

  Serial.println("Connecting gateway to WiFi...");
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  Udp.begin(m2mPort);
  ThingSpeak.begin(client);
}

void loop() {
  int packetSize = Udp.parsePacket();
  if (packetSize > 0) {
    int len = Udp.read(packetBuffer, 254);
    if (len > 0) packetBuffer[len] = '\0';

    String data = String(packetBuffer);
    data.trim();

    if (data.length() > 0) {
      Serial.println("WiFi M2M received: " + data);

      int c1 = data.indexOf(',');
      int c2 = data.indexOf(',', c1 + 1);
      int c3 = data.indexOf(',', c2 + 1);
      int c4 = data.indexOf(',', c3 + 1);

      if (c1 > 0 && c2 > 0 && c3 > 0 && c4 > 0) {
        float temp = data.substring(0, c1).toFloat();
        float hum = data.substring(c1 + 1, c2).toFloat();
        int light = data.substring(c2 + 1, c3).toInt();
        int sound = data.substring(c3 + 1, c4).toInt();
        int aiState = data.substring(c4 + 1).toInt();

        if (millis() - lastCloudUpload >= uploadInterval) {
          ThingSpeak.setField(1, temp);
          ThingSpeak.setField(2, hum);
          ThingSpeak.setField(3, light);
          ThingSpeak.setField(4, sound);
          ThingSpeak.setField(5, aiState);

          int httpCode = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
          if (httpCode == 200) {
            Serial.println("-> Uploaded to ThingSpeak");
          } else {
            Serial.println("-> HTTP error: " + String(httpCode));
          }
          lastCloudUpload = millis();
        }
      }
    }
  }
}
