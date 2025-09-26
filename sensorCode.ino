#include <ESP8266WiFi.h>
#include <FirebaseESP8266.h>  // Make sure this is the correct "Firebase ESP8266 Client" library

// --- WiFi Credentials ---
#define WIFI_SSID     "XXXXXXXX"
#define WIFI_PASSWORD "XXXXXXXX"

// --- Firebase Project Details ---
#define FIREBASE_HOST "XXXXXXXX-XXXXXXXX-XXXXXXXX-XXXXXXXX.firebaseio.com" // Realtime DB URL
#define FIREBASE_AUTH "XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"

// Create Firebase config and auth objects
FirebaseConfig config;
FirebaseAuth auth;
FirebaseData fbdo;

void setup() {
  Serial.begin(9600);
  delay(100);

  // --- Connect to WiFi ---
  Serial.print("Connecting to WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // --- Setup Firebase configuration ---
  config.host = FIREBASE_HOST;
  config.signer.tokens.legacy_token = FIREBASE_AUTH;

  // --- Initialize Firebase with config and auth ---
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  Serial.println("Firebase setup complete. Enter input as: count,timestamp");
}

void loop() {
  // Expected input format: count,timestamp
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    // Validate format
    int commaIndex = input.indexOf(',');
    if (commaIndex == -1) {
      Serial.println("Invalid format. Use: count,timestamp");
      return;
    }

    // Extract values
    String countStr = input.substring(0, commaIndex);
    String timestampStr = input.substring(commaIndex + 1);

    int count = countStr.toInt();

    // --- Create JSON object ---
    FirebaseJson json;
    json.set("count", count);
    json.set("timestamp", timestampStr);

    // Database path
    String path = "/nodemcu/XXXXXXXXXXXXXXXXXXXXXXXX/c";

    Serial.println("\nSending to Firebase...");
    json.toString(Serial, true); // Debug JSON output

    // --- Push JSON to Firebase ---
    if (Firebase.setJSON(fbdo, path, json)) {
      Serial.println("\nData sent successfully!");
    } else {
      Serial.print("Firebase error: ");
      Serial.println(fbdo.errorReason());
    }
  }
}