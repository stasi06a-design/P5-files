#include <WiFiS3.h>
const char* SSID = "(wifi SSID here)";
const char* PASS = "(password here)";

WiFiServer server(80);

bool connectWiFi(unsigned long perTryMs = 8000, int maxTries = 6) {
  unsigned long t0 = millis();
  while (WiFi.status() == WL_NO_MODULE && millis() - t0 < 3000) { delay(50); }

  for (int attempt = 1; attempt <= maxTries; attempt++) {
    Serial.print("WiFi connect attempt "); Serial.print(attempt);
    Serial.print("/"); Serial.println(maxTries);

    WiFi.disconnect();
    delay(200);
    WiFi.begin(SSID, PASS);

    unsigned long start = millis();
    while (millis() - start < perTryMs) {
      if (WiFi.status() == WL_CONNECTED) {
        Serial.println("✅ WiFi connected");
        Serial.print("IP: "); Serial.println(WiFi.localIP());
        return true;
      }
      delay(200);
    }
  }
  Serial.println("❌ WiFi connect timeout");
  return false;
}



void setup() {
  // put your setup code here, to run once:
Serial.println("Connecting to phone hotspot...");
  if (!connectWiFi()) {
    while (!connectWiFi()) { delay(3000); }
  }
  server.begin();
  Serial.println("HTTP server started");

  startMs = millis();
}
}

void loop() {
  // put your main code here, to run repeatedly:
 if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi lost, reconnecting...");
    connectWiFi();
    server.begin();
  }
}
