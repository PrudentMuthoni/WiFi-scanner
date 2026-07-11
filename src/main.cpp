#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "secret.h"

WebServer server(80);
const int led = 2;
int blinkInterval = 500;
unsigned long previousMillis = 0;
bool ledState = LOW;

const char* SSID =SECRET_SSID ;
const char* Pass =SECRET_PASS;

String Page(){
  int scanResult = WiFi.scanComplete();
  String networkList = "";
   if (scanResult == WIFI_SCAN_RUNNING) {
    networkList = "<p>Scanning... Please wait.</p>";
  } else if (scanResult > 0) {
    for (int i = 0; i < scanResult; i++) {
  networkList += "<p>" + WiFi.SSID(i) + " (" + String(WiFi.RSSI(i)) + " dBm)</p>";
    }
    WiFi.scanDelete();
    WiFi.scanNetworks(true, false);
  } else {
    networkList = "<p>No networks found.</p>";
    WiFi.scanNetworks(true, false);
}

  return "<!DOCTYPE html>"
  "<html>"
  "<head>"
  "<title>ESP32</title>"
  "<style>body{font-family:sans-serif; max-width:500px; margin:40px auto; padding: 20px; color:#333;}"
  ".form-section{border:1px solid #ccc; padding:15px; margin-bottom:20px; border-radius:4px;}</style>"
  "</head><body>"
  "<h1>WiFi list</h1>"
  "<div class='form-section'>"
  "<h3>WiFi Networks Available</h3>"
  +networkList+
  "</div>"
  "<div class='form-form-section'>"
  "<h3>LED Settings</h3>"
  "<p>Current Delay: " + String(blinkInterval) + " ms</p>"
  "<form action='/set-delay' method='GET'>"
  "Delay (ms): <input type='number' name='ms' value='" + String(blinkInterval) + "' required>"
  "<br><br>"
  "<input type='submit' value='Update'>"
  "</form>" 
  "</div>"
  "</body>"
  "</html>";
}

void handleRoot(){
  server.send(200, "text/html", Page());
}

void handleSetDelay() {
  if (server.hasArg("ms")) {
    blinkInterval = server.arg("ms").toInt();
    if (blinkInterval < 50) blinkInterval = 50;
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup(){
  Serial.begin(115200);
  pinMode(led, OUTPUT);
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(SSID, Pass);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  WiFi.scanNetworks(true, false);

  server.on("/", handleRoot);
  server.on("/set-delay", handleSetDelay);
  server.begin();
}

void loop() {
  server.handleClient();
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= (unsigned long)blinkInterval) {
    previousMillis = currentMillis;
    ledState = !ledState;
    digitalWrite(led, ledState);
}}