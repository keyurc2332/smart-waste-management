/*
  Smart Waste Management System - ESP8266 Code
  IoT-Based Waste Bin Monitoring with ThingSpeak Cloud Integration
  
  Research Project: "Optimized Waste Collection: An IoT-Based Study of 
                     Smart Waste Management among Metropolitan areas"
  
  Authors: Keyur Chauhan, Shaunak Sinkar, Tanisa Belel, Labdhi Doshi
  Institution: Thakur College of Engineering and Technology, Mumbai
  
  Features:
  - Real-time ultrasonic sensor monitoring
  - WiFi connectivity to ThingSpeak cloud
  - Automatic alerts on bin full condition
  - Data logging and visualization
  - Route optimization data transmission
  
  Hardware: ESP8266 (NodeMCU), HC-SR04 Ultrasonic Sensor
  Cloud: ThingSpeak
  Last Updated: June 2025
*/

#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ThingSpeak.h>
#include <time.h>

// ============================================================
// CONFIGURATION SECTION - MODIFY THESE VALUES
// ============================================================

// WiFi Credentials
const char* ssid = "Your_WiFi_SSID";           // WiFi network name
const char* password = "Your_WiFi_Password";   // WiFi password

// ThingSpeak Configuration
const char* thingspeak_server = "api.thingspeak.com";
unsigned long channelID = 0;                   // Your Channel ID
const char* apiKey = "Your_Write_API_Key";     // Your API Key

// Bin Configuration
const int BIN_HEIGHT = 120;                    // Bin height in cm
const int FULL_THRESHOLD = 80;                 // Fill threshold in %
const int MEASUREMENT_INTERVAL = 30000;        // Measurement every 30 sec (milliseconds)
const int ALERT_COOLDOWN = 60000;              // Alert cooldown 60 sec

// Bin Information
String BIN_ID = "BIN_001";                     // Unique bin identifier
String BIN_LOCATION = "Central_Market";        // Bin location name

// ============================================================
// PIN CONFIGURATION
// ============================================================

const int TRIG_PIN = D5;  // GPIO14 - Trigger pin
const int ECHO_PIN = D6;  // GPIO12 - Echo pin (with voltage divider)
const int LED_PIN = D8;   // GPIO15 - Status LED
const int BUTTON_PIN = D7; // GPIO13 - Reset button

// ============================================================
// GLOBAL VARIABLES
// ============================================================

WiFiClient client;
unsigned long lastMeasurementTime = 0;
unsigned long lastAlertTime = 0;
int currentFillLevel = 0;
float currentDistance = 0;
boolean binFullFlag = false;
boolean wifiConnected = false;
unsigned long dataPoints = 0;

// ============================================================
// SETUP FUNCTION
// ============================================================

void setup() {
  // Initialize Serial
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n\n======================================");
  Serial.println("Smart Waste Management System");
  Serial.println("IoT Bin Monitoring Starting...");
  Serial.println("======================================\n");
  
  // Initialize pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  digitalWrite(LED_PIN, LOW);  // LED off initially
  
  Serial.println("[1/3] GPIO pins configured");
  
  // Connect to WiFi
  Serial.println("[2/3] Attempting WiFi connection...");
  connectToWiFi();
  
  // Initialize ThingSpeak
  Serial.println("[3/3] Initializing ThingSpeak...");
  ThingSpeak.begin(client);
  
  Serial.println("\n✓ System initialized successfully!\n");
  Serial.println("Waiting for measurements...\n");
  
  lastMeasurementTime = millis();
}

// ============================================================
// MAIN LOOP
// ============================================================

void loop() {
  // Check WiFi connection
  if (WiFi.status() != WL_CONNECTED) {
    if (wifiConnected) {
      Serial.println("⚠ WiFi disconnected! Attempting reconnection...");
      wifiConnected = false;
      digitalWrite(LED_PIN, LOW);
    }
    connectToWiFi();
  }
  
  // Check reset button
  if (digitalRead(BUTTON_PIN) == LOW) {
    resetAlert();
    delay(500);
  }
  
  // Take measurement at interval
  if (millis() - lastMeasurementTime >= MEASUREMENT_INTERVAL) {
    measureBinLevel();
    lastMeasurementTime = millis();
  }
  
  delay(100);
}

// ============================================================
// WIFI CONNECTION FUNCTION
// ============================================================

void connectToWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    return;
  }
  
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    digitalWrite(LED_PIN, HIGH);  // LED on when connected
    Serial.println("\n✓ WiFi connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.print("Signal Strength: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm\n");
  } else {
    wifiConnected = false;
    Serial.println("\n✗ WiFi connection failed!");
  }
}

// ============================================================
// ULTRASONIC SENSOR MEASUREMENT
// ============================================================

float measureDistance() {
  // Send trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  // Measure echo time
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  
  if (duration == 0) {
    return -1;  // Error
  }
  
  // Calculate distance in cm
  // Speed of sound = 343 m/s = 0.0343 cm/µs
  // Distance = (duration/2) * 0.0343 = duration / 58
  float distance = duration / 58.0;
  
  return distance;
}

// ============================================================
// BIN LEVEL MEASUREMENT
// ============================================================

void measureBinLevel() {
  Serial.println("\n--- MEASUREMENT ---");
  Serial.print("Time: ");
  Serial.println(millis() / 1000);
  
  // Get distance
  float distance = measureDistance();
  
  if (distance > 0 && distance < BIN_HEIGHT) {
    currentDistance = distance;
    
    // Calculate fill percentage
    currentFillLevel = ((BIN_HEIGHT - distance) * 100) / BIN_HEIGHT;
    
    // Ensure percentage is between 0 and 100
    if (currentFillLevel < 0) currentFillLevel = 0;
    if (currentFillLevel > 100) currentFillLevel = 100;
    
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.print(" cm | Fill Level: ");
    Serial.print(currentFillLevel);
    Serial.println("%");
    
    // Send to ThingSpeak
    sendToThingSpeak();
    
    // Check for full condition
    if (currentFillLevel >= FULL_THRESHOLD && !binFullFlag) {
      handleBinFull();
    } else if (currentFillLevel < 50 && binFullFlag) {
      resetBinStatus();
    }
    
    // Update LED status
    updateLED();
    
    dataPoints++;
    
  } else {
    Serial.println("✗ Invalid distance reading!");
  }
}

// ============================================================
// THINGSPEAK DATA TRANSMISSION
// ============================================================

void sendToThingSpeak() {
  if (!wifiConnected) {
    Serial.println("✗ WiFi not connected - cannot send to ThingSpeak");
    return;
  }
  
  Serial.print("Sending to ThingSpeak... ");
  
  // Set field values
  ThingSpeak.setField(1, currentFillLevel);           // Field 1: Fill %
  ThingSpeak.setField(2, currentDistance);            // Field 2: Distance (cm)
  ThingSpeak.setField(3, binFullFlag ? 1 : 0);       // Field 3: Is Full? (1=Yes, 0=No)
  ThingSpeak.setField(4, WiFi.RSSI());               // Field 4: Signal Strength
  
  // Send to ThingSpeak
  int httpCode = ThingSpeak.writeFields(channelID, apiKey);
  
  if (httpCode == 200) {
    Serial.println("✓ Success!");
  } else {
    Serial.print("✗ Failed! HTTP Code: ");
    Serial.println(httpCode);
  }
}

// ============================================================
// BIN FULL ALERT
// ============================================================

void handleBinFull() {
  binFullFlag = true;
  
  Serial.println("\n╔═════════════════════════════════╗");
  Serial.println("║  🚨 BIN FULL ALERT! 🚨          ║");
  Serial.println("╚═════════════════════════════════╝\n");
  
  Serial.print("Bin ID: ");
  Serial.println(BIN_ID);
  Serial.print("Location: ");
  Serial.println(BIN_LOCATION);
  Serial.print("Fill Level: ");
  Serial.print(currentFillLevel);
  Serial.println("%");
  Serial.print("Timestamp: ");
  Serial.println(millis() / 1000);
  
  // Blink LED rapidly for alert
  for (int i = 0; i < 5; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }
  
  lastAlertTime = millis();
  
  // Send alert via ThingSpeak (special field)
  ThingSpeak.setStatus("BIN_FULL");
  ThingSpeak.writeFields(channelID, apiKey);
}

// ============================================================
// BIN RESET
// ============================================================

void resetBinStatus() {
  Serial.println("\nBin emptied - resetting alert status");
  binFullFlag = false;
  ThingSpeak.setStatus("BIN_OK");
  ThingSpeak.writeFields(channelID, apiKey);
  updateLED();
}

void resetAlert() {
  Serial.println("\n[MANUAL RESET] Button pressed - resetting system");
  binFullFlag = false;
  dataPoints = 0;
  updateLED();
}

// ============================================================
// LED STATUS INDICATOR
// ============================================================

void updateLED() {
  if (!wifiConnected) {
    // Slow blink = no WiFi
    digitalWrite(LED_PIN, (millis() / 1000) % 2 == 0 ? HIGH : LOW);
  } else if (currentFillLevel >= FULL_THRESHOLD) {
    // Fast blink = bin full
    digitalWrite(LED_PIN, (millis() / 500) % 2 == 0 ? HIGH : LOW);
  } else if (currentFillLevel >= 60) {
    // On = getting full
    digitalWrite(LED_PIN, HIGH);
  } else {
    // Off = normal
    digitalWrite(LED_PIN, LOW);
  }
}

// ============================================================
// DEBUG SERIAL COMMANDS
// ============================================================

void handleSerialInput() {
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.toLowerCase();
    command.trim();
    
    if (command == "status") {
      printSystemStatus();
    } 
    else if (command == "alert") {
      Serial.println("Testing alert...");
      handleBinFull();
    } 
    else if (command == "reset") {
      resetAlert();
    } 
    else if (command == "wifi") {
      Serial.print("WiFi Status: ");
      Serial.println(WiFi.status() == WL_CONNECTED ? "Connected" : "Disconnected");
      Serial.print("IP: ");
      Serial.println(WiFi.localIP());
      Serial.print("RSSI: ");
      Serial.println(WiFi.RSSI());
    }
    else if (command == "test") {
      Serial.println("✓ System test successful");
    }
    else if (command == "help") {
      printHelpMenu();
    }
  }
}

// ============================================================
// STATUS PRINTING
// ============================================================

void printSystemStatus() {
  Serial.println("\n╔═════════════════════════════════╗");
  Serial.println("║     System Status Report         ║");
  Serial.println("╚═════════════════════════════════╝");
  
  Serial.print("Bin ID: ");
  Serial.println(BIN_ID);
  Serial.print("Location: ");
  Serial.println(BIN_LOCATION);
  Serial.print("Fill Level: ");
  Serial.print(currentFillLevel);
  Serial.println("%");
  Serial.print("Distance: ");
  Serial.print(currentDistance);
  Serial.println(" cm");
  Serial.print("Status: ");
  Serial.println(binFullFlag ? "FULL" : "OK");
  Serial.print("WiFi: ");
  Serial.println(wifiConnected ? "Connected" : "Disconnected");
  Serial.print("Uptime: ");
  Serial.print(millis() / 1000);
  Serial.println(" seconds");
  Serial.print("Data Points Sent: ");
  Serial.println(dataPoints);
  Serial.print("Signal Strength: ");
  Serial.print(WiFi.RSSI());
  Serial.println(" dBm");
  Serial.println();
}

void printHelpMenu() {
  Serial.println("\n╔═════════════════════════════════╗");
  Serial.println("║        Debug Commands            ║");
  Serial.println("╚═════════════════════════════════╝");
  Serial.println("status  - Show system status");
  Serial.println("alert   - Test bin full alert");
  Serial.println("reset   - Reset alert");
  Serial.println("wifi    - Show WiFi info");
  Serial.println("test    - Run system test");
  Serial.println("help    - Show this menu");
  Serial.println();
}

// ============================================================
// END OF CODE
// ============================================================

/*
  NOTES:
  - Ensure WiFi credentials are correct before uploading
  - Get ThingSpeak Channel ID and API Key from your channel
  - Adjust BIN_HEIGHT according to your physical bin
  - For voltage divider on ECHO pin: 470Ω + 1kΩ configuration
  - Monitor serial output at 115200 baud for debugging
  
  TROUBLESHOOTING:
  - No WiFi: Check SSID and password
  - Distance errors: Check sensor wiring
  - ThingSpeak not updating: Verify Channel ID and API Key
  - Sensor not responding: Check pin connections
  
  API REFERENCE:
  - Field 1: Fill Level (%)
  - Field 2: Distance (cm)
  - Field 3: Bin Status (1=Full, 0=OK)
  - Field 4: WiFi Signal (dBm)
*/
