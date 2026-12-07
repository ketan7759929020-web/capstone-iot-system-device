#include <WiFi.h>
#include <HTTPClient.h>

// Secrets are NOT hardcoded here; replace via build flags / local secrets header (kept out of git)
#ifndef WIFI_SSID
#define WIFI_SSID "REPLACE_WITH_WIFI_SSID"
#endif

#ifndef WIFI_PASSWORD
#define WIFI_PASSWORD "REPLACE_WITH_WIFI_PASSWORD"
#endif

const char* telemetryEndpoint = "https://httpbin.org/post";
const int relayPin = 2;               // Actuator / indicator pin
const unsigned long sampleIntervalMs = 5000;

unsigned long lastSampleTime = 0;
unsigned long lastReconnectAttemptMs = 0;
const unsigned long reconnectBackoffMs = 5000;

bool relayState = false;

void ensureNetworkConnected() {
  if (WiFi.status() == WL_CONNECTED) return;

  unsigned long now = millis();
  if (now - lastReconnectAttemptMs < reconnectBackoffMs) return;
  lastReconnectAttemptMs = now;

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println("Attempting non-blocking Wi-Fi reconnect...");
}

void sendTelemetry(float temperatureC, int humidityPct, bool actuatorOn) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Offline: buffering/skipping cloud send until Wi-Fi is up.");
    return;
  }

  HTTPClient http;
  http.begin(telemetryEndpoint);
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(3000);

  String jsonPayload = "{\"device\":\"capstone-iot-01\","
                       "\"temperature_c\":" + String(temperatureC, 1) + ","
                       "\"humidity_pct\":" + String(humidityPct) + ","
                       "\"actuator_on\":" + String(actuatorOn ? "true" : "false") + ","
                       "\"uptime_s\":" + String(millis() / 1000) + "}";

  int httpCode = http.POST(jsonPayload);
  if (httpCode > 0) {
    Serial.print("Telemetry posted. HTTP status: ");
    Serial.println(httpCode);
  } else {
    Serial.print("Telemetry post failed: ");
    Serial.println(http.errorToString(httpCode));
  }
  http.end();
}

void setup() {
  Serial.begin(115200);
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW);
  ensureNetworkConnected();
}

void loop() {
  ensureNetworkConnected();

  unsigned long now = millis();
  if (now - lastSampleTime >= sampleIntervalMs) {
    lastSampleTime = now;

    // Simulated sensor reading + simple threshold control
    float tempC = random(220, 340) / 10.0;
    int humidity = random(40, 75);

    relayState = (tempC >= 30.0);
    digitalWrite(relayPin, relayState ? HIGH : LOW);

    sendTelemetry(tempC, humidity, relayState);
  }
}
