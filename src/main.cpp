#include <Arduino.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>
#include <functions.h> // Include the functions header file

// Start HTTP server on port 80..
ESP8266WebServer server(80);
// Server Connection
WiFiClient serverClient;

const u_int8_t blueLED = LED_BUILTIN;  // 2 | D4;
bool blueLedStatus = LOW;

const u_int8_t redLED = LED_BUILTIN_AUX;  // 16 | D0;
bool redLedStatus = LOW;

const u_int8_t lightBulb = D5;  // Bulb connected to GPIO pin D5
bool lightBulbStatus = LOW;

void switchBuiltInLED(uint8_t pin, uint8_t val) {
  return digitalWrite(pin, !val);
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  delay(100);

  // Initialize Led pins
  pinMode(redLED, OUTPUT);
  pinMode(blueLED, OUTPUT);
  pinMode(lightBulb, OUTPUT);

  // Switch off the BUILT_IN LEDS
  switchBuiltInLED(redLED, LOW);
  switchBuiltInLED(blueLED, LOW);

  // Connect to the Wifi network
  connectWifi(redLED);

  // Respond to Server requets

  server.on("/", [] {
    server.send(200, "text/html", (lightBulbStatus) ? "On" : "Off");
  });
  // Switch Bulb on
  server.on("/ledon", []() {
    switchBuiltInLED(redLED, HIGH);
    lightBulbStatus = HIGH;
    server.send(200, "text/html", "Relax as I Switch off the light");
    switchBuiltInLED(redLED, LOW);
    serverClient.stop();
  });
  // Switch off the Bulb
  server.on("/ledoff", [] {
    lightBulbStatus = LOW;
    server.send(200, "text/html", "Assred... Let's light up this shit");
    serverClient.stop();
  });
  server.keepAlive(false);
  server.begin();
  Serial.println("HTTP server Started");
}

void loop() {
  // put your main code here, to run repeatedly:
  serverClient = server.client();
  server.handleCliplatform ent();
  switchBuiltInLED(redLED, redLedStatus);    // Set it to Led status
  switchBuiltInLED(blueLED, lightBulbStatus);  // Set it to Led status
  digitalWrite(lightBulb, lightBulbStatus);  // Set the bulb accordingly
}