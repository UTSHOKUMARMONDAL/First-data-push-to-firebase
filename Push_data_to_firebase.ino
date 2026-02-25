
// Add the bellow link to file-->preference-->settings-->additional boards managers URLs
//http://arduino.esp8266.com/stable/package_esp8266com_index.json


//<<-------- the other requermets -------------->>

// Board Manager Requerments
// 1.esp8266 by ESP8266 Community

// Library Manager

// 1.Firebase ESP Client by	Mobizt
// 2.DHT sensor library	Adafruit
// 3.Adafruit Unified Sensor	Adafruit

// optional board manager

// 1.Arduinojson by benoit Blanchon
// 2.Firebasejson by mobitz




#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <DHT.h>
#include <Firebase_ESP_Client.h>

// Helper for status printing
#include <addons/TokenHelper.h>
#include <addons/RTDBHelper.h>

// WiFi credentials
#define WIFI_SSID "Hopeless"
#define WIFI_PASSWORD "01865884889"

// Firebase credentials
// 1. DATABASE_URL: Do NOT include "https://" or any "/" at the end
#define DATABASE_URL "iot-project-4fe1c-default-rtdb.firebaseio.com"
// 2. DATABASE_SECRET: Get this from Project Settings -> Service Accounts -> Database Secrets
#define DATABASE_SECRET "AIzaSyDB49MUmpOjrLnBaIcvWK1WVsWz9Oae2lk"
#define DHTPIN D4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

void setup() {
  Serial.begin(115200);
  dht.begin();

  // Connect to WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\nWiFi Connected!");

  // --- NEW AUTHENTICATION METHOD ---
  config.database_url = DATABASE_URL;
  config.signer.tokens.legacy_token = DATABASE_SECRET; 

  // Initialize Firebase with the legacy token
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
  
  Serial.println("Firebase Initialized with Secret Key");
}

void loop() {
  // Check if Firebase is ready
  if (Firebase.ready()) {
    
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("Failed to read from DHT sensor!");
    } else {
      Serial.printf("Temp: %.2f | Hum: %.2f\n", temperature, humidity);

      // Send Temperature to /Sensor/Temperature
      if (Firebase.RTDB.setFloat(&fbdo, "/Sensor/Temperature", temperature)) {
        Serial.println("Data Uploaded to Firebase!");
      } else {
        Serial.print("Upload Failed: ");
        Serial.println(fbdo.errorReason());
      }

      // Send Humidity to /Sensor/Humidity
      Firebase.RTDB.setFloat(&fbdo, "/Sensor/Humidity", humidity);
    }
  } else {
    Serial.println("Firebase not ready yet...");
  }

  Serial.println("-----------------------------------");
  delay(10000); // Wait 10 seconds
}