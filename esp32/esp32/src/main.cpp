/*********** BLYNK ***********/
#define BLYNK_TEMPLATE_ID "TMPL6tuvslaG6"
#define BLYNK_TEMPLATE_NAME "nhiệt độ"
#define BLYNK_AUTH_TOKEN "DbzH7cMtsw3j-1NZLoo6ZL0xsriRdTEU"
#define BLYNK_PRINT Serial

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <BlynkSimpleEsp32.h>
#include "DHT.h"

/*********** WIFI ***********/
char ssid[] = "Tenda_805720";
char pass[] = "135792468";

/*********** DHT ***********/
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

/*********** GOOGLE SHEET ***********/
String sheetURL =
"https://script.google.com/macros/s/AKfycbysDT7WPzAN0aVJI5pubavVzXzfDl3_yeTGKJuJ4iQk7evIcNHl-nmNYcPv86DmpG_c/exec";

BlynkTimer timer;

float temp = 0;
float humi = 0;

/*********** READ DHT ***********/
void readDHT() {
  temp = dht.readTemperature();
  humi = dht.readHumidity();
}

/*********** SEND BLYNK ***********/
void sendBlynk() {
  if (!isnan(temp) && !isnan(humi)) {
    Blynk.virtualWrite(V0, temp);
    Blynk.virtualWrite(V1, humi);
  }
}

/*********** SEND GOOGLE SHEET ***********/
void sendSheet() {
  if (WiFi.status() == WL_CONNECTED && !isnan(temp)) {
    HTTPClient http;
    String url = sheetURL +
      "?temp=" + String(temp) +
      "&humi=" + String(humi);

    http.begin(url);
    http.GET();
    http.end();
  }
}

/*********** SETUP ***********/
void setup() {
  Serial.begin(9600);
  dht.begin();

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(2000L, readDHT);     // đọc cảm biến
  timer.setInterval(3000L, sendBlynk);   // gửi Blynk
  timer.setInterval(10000L, sendSheet);  // gửi Sheet (CHẬM)
}

void loop() {
  Blynk.run();
  timer.run();
}

BLYNK_CONNECTED() {
  Serial.println("Blynk connected!");
}
