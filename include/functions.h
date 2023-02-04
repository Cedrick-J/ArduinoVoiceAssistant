#include <Arduino.h>
#include <ESP8266WebServer.h>
#include <ESP8266WiFi.h>

// Try to connect to wifi if fails create a wifi access point
int8_t maxWifiConnectionAttempts = 10;
int8_t wifiConnectionAttempts = 0;

void connectWifi(u_int8_t signalLed) {
  // Station Mode SSID and Password
  const char *station_ssid = "Kailey";
  const char *station_password = "uknowitbruh";

  // Desired Access Point SSID and Password
  const char *ap_ssid = "HomeAssistant";
  const char *ap_password = "cedrickisthepassword";

  // Try to connect to wifi if fails create a wifi access point

  while (WiFi.status() != WL_CONNECTED && WiFi.getMode() != WIFI_AP) {
    delay(200);
    // Try to connect to wifi for 10 times
    //
    if (wifiConnectionAttempts < maxWifiConnectionAttempts) {
      digitalWrite(signalLed, LOW);
      if (wifiConnectionAttempts == 0) {  // First attempt to connect to wifi
        // Connect to wifi in station mode
        WiFi.mode(WIFI_STA);
        WiFi.begin(station_ssid, station_password);
        Serial.println("Connecting to: ");
        Serial.print(station_ssid);
        Serial.print(" ");
        wifiConnectionAttempts++;
      } else {
        delay(200);
        Serial.print(".");
        digitalWrite(signalLed, HIGH);
        wifiConnectionAttempts++;
      }
    }

    // Switch to access point mode if wifi connection fails
    //
    else if (wifiConnectionAttempts >= maxWifiConnectionAttempts) {
      WiFi.mode(WIFI_AP);
      if (WiFi.softAP(ap_ssid, ap_password)) {
        Serial.print("Access Point is Created with SSID: ");
        Serial.println(ap_ssid);
      } else {
        Serial.println("Access Point creation failed");
      }
    }
  }

  // Print the IP address
  Serial.print("IP: ");
  if (WiFi.getMode() == WIFI_STA) {
    Serial.println(WiFi.localIP());
  } else if (WiFi.getMode() == WIFI_AP) {
    Serial.println(WiFi.softAPIP());
  }
}

// Connect to wifi in station mode
void connectSatationMode() {
  /* SSID and Password*/
  const char *ssid = "Kailey";
  const char *password = "uknowitbruh";
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
}

// Connect to wifi in access point mode
void connectAccessPointMode() {
  /* SSID and Password*/

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
}