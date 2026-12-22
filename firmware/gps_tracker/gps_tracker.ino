// Smart Blind Stick, ESP8266 NodeMCU: reads the NEO-6M GPS and shows the location on a web page.
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <SoftwareSerial.h>
#include "nmea.h"

// Fill these in before uploading, and don't commit your real password.
const char *WIFI_NAME = "YOUR_WIFI_NAME";
const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

SoftwareSerial gps(D6, D7);  // D6 receives from the GPS TX pin, D7 sends to its RX pin
// shortcut: anyone on the same Wi-Fi can open the page, add a login before using a shared network
ESP8266WebServer server(80);

char line[100];
uint8_t lineLength = 0;
Position position;
bool hasPosition = false;
uint32_t positionTime = 0;
bool wasConnected = false;

void readGps() {
  while (gps.available()) {
    char c = gps.read();
    if (c == '$') lineLength = 0;  // a new sentence always starts here
    if (c == '\n') {
      line[lineLength] = '\0';
      if (parseRmc(line, position)) {
        hasPosition = true;
        positionTime = millis();
      }
      lineLength = 0;
    } else if (lineLength < sizeof(line) - 1) {
      line[lineLength++] = c;
    }
  }
}

void sendPage() {
  String page = F("<!DOCTYPE html><html lang='en'><meta charset='utf-8'><meta http-equiv='refresh' content='5'>"
                  "<meta name='viewport' content='width=device-width'><title>Smart Blind Stick</title>"
                  "<h1>Smart Blind Stick</h1>");
  if (hasPosition) {
    String place = String(position.lat / 1e6, 6) + "," + String(position.lon / 1e6, 6);
    page += "<p>Location: " + place + "</p><p>Updated " + String((millis() - positionTime) / 1000) +
            " seconds ago</p><p><a href='https://www.google.com/maps?q=" + place + "'>Open in Google Maps</a></p>";
  } else {
    page += F("<p>Waiting for a GPS fix. This works best outdoors.</p>");
  }
  server.send(200, "text/html", page);
}

void setup() {
  Serial.begin(115200);
  gps.begin(9600);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);  // reconnects by itself if the signal drops
  server.on("/", sendPage);
  server.begin();
}

void loop() {
  readGps();
  server.handleClient();

  bool connected = WiFi.status() == WL_CONNECTED;
  if (connected && !wasConnected) {
    Serial.print("Open http://");
    Serial.println(WiFi.localIP());
  }
  wasConnected = connected;
}
