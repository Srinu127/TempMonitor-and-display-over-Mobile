#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "DHT.h"

#define DHTPIN D2        // GPIO4 (same as your ESP32 pin 4)
#define DHTTYPE DHT11
#define wifiLed D1

//const char* ssid = "Redmi 14C 5G";
//const char* password = "12345678";
const char* ssid = "MWSLAB2";
const char* password = "Bit1234@";

DHT dht(DHTPIN, DHTTYPE);
ESP8266WebServer server(80);

float temperature;
float humidity;

void handleRoot() {
  String html = "<!DOCTYPE html><html>";
  
  html += "<head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<meta http-equiv='refresh' content='2'/>";
  
  html += "<style>";
  html += "body { font-family: Arial; text-align: center; background-color: #ffb703;}"; //black #f2f2f2; Orange = #ffb703;
  html += "h1 { font-size: 30px; }";
  html += "h2 { font-size: 25px; }";
  html += "h3 { font-size: 20px; }";
  html += ".card { background: white; padding: 15px; margin: 15px; border-radius: 10px; box-shadow: 0 0 5px rgba(0,0,0,0.1); }";
  html += ".value { font-size: 50px; font-weight: bold; color: #007BFF; }";  //  #e63946
  html += ".label { font-size: 40px; color: #e63946; }"; //     color: #555; = black , red= #e63946; }"
  html += "</style>";
  
  html += "<title>ESP8266 Weather</title>";
  html += "</head>";
  
  html += "<body>";
  html += "<h1>Temperature Monitor</h1>";
  //html += "<h1>ESP8266 DHT11</h1>";
  html += "<h2> by Sapna Dewangan</h2>";
  html += "<h3> Guided by Akansha Sahu mam</h3>";
  html += "<div class='card'>";
  html += "<p class='label'>Temperature</p>";
  html += "<p class='value'>" + String(temperature) + " &deg;C</p>";
  html += "</div>";
  
  html += "<div class='card'>";
  html += "<p class='label'>Humidity</p>";
  html += "<p class='value'>" + String(humidity) + " %</p>";
  html += "</div>";
  
  html += "</body></html>";
  
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(wifiLed, OUTPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
    digitalWrite(wifiLed,LOW);

      }

  Serial.println("\nConnected!");
  digitalWrite(wifiLed,HIGH);
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  server.handleClient();
}