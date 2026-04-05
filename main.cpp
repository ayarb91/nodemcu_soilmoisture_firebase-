#define ENABLE_USER_AUTH
#define ENABLE_DATABASE

#include <Arduino.h>

#if defined(ESP32)
#include <WiFi.h>
#elif defined(ESP8266)
#include <ESP8266WiFi.h>
#endif

#include <WiFiClientSecure.h>
#include <FirebaseClient.h>
#include <ExampleFunctions.h>

// WiFi credentials
#define WIFI_SSID "xxxxxxxxxxxxxx"
#define WIFI_PASSWORD "xxxxxxxx"

#define Web_API_KEY "xxxxxxxxxxxxxxxxxxxxxxxx"
#define DATABASE_URL "xxxxxxxxxxxxxxxxxxxxxx"
#define USER_EMAIL "xxxxxxxxxxxxxxxxx"
#define USER_PASS "xxxxxxxxxxxxxxx"

// Firebase objects
UserAuth user_auth(Web_API_KEY, USER_EMAIL, USER_PASS);
SSL_CLIENT ssl_client;
FirebaseApp app;
using AsyncClient = AsyncClientClass;
AsyncClient aClient(ssl_client);
RealtimeDatabase Database;

// Sensor Pin
const int sensorPin = A0;

// Timer & Path
unsigned long lastSend = 0;
String sensorPath = "/sensor/moisture";

// Function prototype
void processData(AsyncResult &aResult);

void initWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(1000);
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());
}

void setup() {
  Serial.begin(115200);

  initWiFi();

  ssl_client.setInsecure();
  #if defined(ESP8266)
    ssl_client.setBufferSizes(2048, 512);
  #endif

  // Initialize Firebase
  initializeApp(aClient, app, getAuth(user_auth), processData, "authTask");

  app.getApp<RealtimeDatabase>(Database);
  Database.url(DATABASE_URL);
}

void loop() {
  app.loop();

  if (app.ready() && (millis() - lastSend > 10000 || lastSend == 0)) {
    lastSend = millis();

    int moisture = analogRead(sensorPin);
    
    int moisturePercent = map(moisture, 1024, 200, 0, 100);
    
    moisturePercent = constrain(moisturePercent, 0, 100);

    Serial.printf("Raw: %d | Humidity: %d%%\n", moisture, moisturePercent);
    
    Database.set(aClient, "/sensor/humidity_percent", moisturePercent, processData);
  }
}


void processData(AsyncResult &aResult) {
  if (!aResult.isResult()) return;

  if (aResult.isError()) {
    Serial.printf("Firebase Error: %s\n", aResult.error().message().c_str());
  }

  if (aResult.available()) {
    
    if (aResult.uid() != "authTask") {
       Serial.println("Data sent successfully to Firebase!");
    }
  }
}