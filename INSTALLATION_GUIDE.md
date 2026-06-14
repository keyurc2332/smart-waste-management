# 🔧 Complete Installation Guide

**Detailed setup for Smart Waste Management System**

---

## Phase 1: Prerequisites

### Software Requirements
- Arduino IDE v1.8.0+
- ESP8266 Board Package
- Libraries: ESP8266WiFi, ThingSpeak, ArduinoJson
- Stable WiFi connection
- ThingSpeak account

### Hardware Requirements
- ESP8266 NodeMCU
- HC-SR04 Ultrasonic Sensor
- USB Cable (Micro)
- Power supply (5V/2A)
- Breadboard & jumper wires
- Resistors: 470Ω, 1kΩ (for voltage divider)

---

## Phase 2: Arduino IDE Setup

### Step 1: Install Arduino IDE
```
1. Download from: https://www.arduino.cc/en/software
2. Install for your OS (Windows/Mac/Linux)
3. Launch Arduino IDE
```

### Step 2: Add ESP8266 Board
```
1. File → Preferences
2. Boards Manager URLs, paste:
   http://arduino.esp8266.com/stable/package_esp8266com_index.json
3. Tools → Board Manager
4. Search "esp8266"
5. Install "esp8266 by ESP8266 Community"
6. Wait for download (~100MB)
```

### Step 3: Select Board
```
1. Tools → Board → NodeMCU 1.0 (ESP8266-12E)
2. Tools → Upload Speed → 115200
3. Tools → CPU Frequency → 80 MHz
4. Tools → Flash Size → 4M (1M SPIFFS)
```

### Step 4: Install Libraries
```
1. Sketch → Include Library → Manage Libraries
2. Search "ESP8266WiFi" → Install (built-in)
3. Search "ThingSpeak" → Install
4. Search "ArduinoJson" → Install
5. Restart Arduino IDE
```

---

## Phase 3: Hardware Assembly

### Pin Connections
```
HC-SR04 Sensor Pins:
├─ VCC  (Red)     → 5V on breadboard
├─ GND  (Black)   → GND
├─ TRIG (Yellow)  → D5 (GPIO14)
└─ ECHO (Green)   → Voltage Divider → D6 (GPIO12)

Voltage Divider for ECHO:
├─ ECHO directly → 470Ω resistor
│                  └─ GPIO12 (D6)
│                      └─ 1kΩ resistor
│                          └─ GND
```

### Assembly Steps
```
1. Place breadboard on table
2. Insert ESP8266 on breadboard
3. Insert HC-SR04 sensor connections:
   - VCC to +5V rail
   - GND to -GND rail
   - TRIG to D5
   - ECHO through voltage divider to D6
4. Connect USB cable to ESP8266
5. Connect power supply
```

### Voltage Divider (IMPORTANT!)
```
Why needed: HC-SR04 outputs 5V, ESP8266 accepts max 3.3V

Circuit:
HC-SR04 ECHO (5V)
     ↓
   470Ω resistor
     ↓
   [junction]  ← connects to ESP8266 D6 (GPIO12)
     ↓
   1kΩ resistor
     ↓
    GND

Ratio: 5V * 1k/(470+1k) ≈ 3.3V ✓
```

---

## Phase 4: Code Configuration

### Download Code
```
1. Get ESP8266_SmartWaste.ino
2. Open in Arduino IDE
3. Don't modify yet!
```

### Update WiFi Credentials
**Line 25-26:** Change to your WiFi
```cpp
const char* ssid = "Your_WiFi_Name";
const char* password = "Your_WiFi_Password";
```

### Update ThingSpeak Details
**Line 30-32:** Add your cloud credentials
```cpp
unsigned long channelID = 2157633;      // Your Channel ID
const char* apiKey = "YOUR_API_KEY";    // Your API Key
```

### Adjust Bin Parameters
**Line 35-36:** Your bin height
```cpp
const int BIN_HEIGHT = 120;  // cm (adjust to your bin)
const int FULL_THRESHOLD = 80;  // percentage (alerting level)
```

---

## Phase 5: Upload Code

### Connect ESP8266
```
1. Plug USB cable into ESP8266
2. Check "Tools → Port" shows COM port
3. Windows: COMX (USB-Serial CH340)
4. Mac/Linux: /dev/ttyUSBX or /dev/ttyUsbSerial-*
```

### Upload
```
1. Sketch → Verify (check for errors)
2. Sketch → Upload (Ctrl+U)
3. Watch upload progress bar
4. Should complete in 30-60 seconds
5. "Done uploading" message appears
```

### Monitor Output
```
1. Tools → Serial Monitor
2. Set baud rate to 115200
3. ESP8266 restarts automatically
4. Watch startup messages:
   - GPIO pins configured
   - WiFi connection status
   - ThingSpeak initialization
   - "Waiting for measurements..."
```

---

## Phase 6: Testing & Calibration

### Distance Calibration
```
1. Measure exact distance to inside of bin
2. Serial Monitor shows: "Distance: XX cm"
3. Check if accurate (±1cm)
4. If off, check voltage divider
```

### Fill Level Testing
```
1. Sensor at 100cm = 20cm waste = 80% full
2. Move object to sensor slowly
3. Watch percentage increase
4. Move away, watch percentage decrease
```

### ThingSpeak Verification
```
1. Serial Monitor shows: "Sending to ThingSpeak... ✓"
2. Open ThingSpeak channel
3. Refresh page
4. See data point on graph
5. Wait ~30 seconds for next update
```

### WiFi Testing
```
Command: wifi (in Serial Monitor)
Output:
- WiFi Status: Connected
- IP: 192.168.x.x
- RSSI: -45 dBm (signal strength)
```

### Full Alert Testing
```
1. Place object above sensor
2. When fill > 80%:
   - LED blinks rapidly
   - Serial shows "BIN FULL ALERT!"
   - ThingSpeak Status field updates
3. Remove object
4. Alert resets when < 50%
```

---

## Phase 7: Real-World Deployment

### Mount on Actual Bin
```
1. Secure ESP8266 in waterproof case
2. Mount ultrasonic sensor on bin lid
3. Ensure sensor points straight down
4. No obstructions above sensor
5. Keep WiFi antenna exposed
6. Secure with brackets/fasteners
```

### Power Options
```
Option 1: USB Power Bank (7-10 days)
Option 2: 5V Solar Panel + Battery
Option 3: Permanent 5V AC Adapter
Option 4: Thick Li-Po Battery (weeks)
```

### Environmental Protection
```
1. Use weather-resistant case
2. Silicone seal cable entries
3. Protect WiFi antenna
4. Keep electronics dry
5. Test in rain before deployment
```

---

## Phase 8: Multi-Bin Setup

### For Multiple Sensors
```
1. Get additional ESP8266 + sensors
2. Repeat assembly for each
3. Give each unique Bin ID:
   const String BIN_ID = "BIN_002";
4. Create separate ThingSpeak channels (OR)
5. Use different fields in same channel
```

### Network Setup
```
Each ESP8266:
- Connects to same WiFi
- Has unique hostname
- Sends to ThingSpeak separately
- Independent power supply
```

---

## Phase 9: Troubleshooting

### No Serial Output
```
Problem: Nothing appears in Serial Monitor
Solution:
1. Check USB cable (try different port)
2. Check baud rate = 115200
3. Try different COM port
4. Restart Arduino IDE
5. Reflash firmware
```

### WiFi Not Connecting
```
Problem: Stuck on WiFi connection
Solution:
1. Verify SSID (exact spelling)
2. Verify password (check spaces)
3. Check WiFi range (within 10m)
4. Restart WiFi router
5. Check 2.4GHz band (5GHz won't work)
```

### Sensor No Response
```
Problem: Distance readings = -1 or 0
Solution:
1. Check all pin connections
2. Verify voltage divider circuit
3. Test with multimeter
4. Try different sensor
5. Check power supply voltage
```

### ThingSpeak Not Updating
```
Problem: No data in ThingSpeak
Solution:
1. Verify API Key exactly
2. Check Channel ID
3. Verify WiFi connected (serial shows)
4. Check field numbers match code
5. Try manual ThingSpeak update
```

---

## Final Verification Checklist

- [ ] Arduino IDE installed with ESP8266
- [ ] All libraries installed
- [ ] Hardware assembled correctly
- [ ] Code updated with credentials
- [ ] Serial Monitor showing readings
- [ ] WiFi connected and stable
- [ ] ThingSpeak receiving data
- [ ] Sensor readings accurate
- [ ] Alert system working
- [ ] Case waterproofed
- [ ] Ready for deployment

---

**System fully installed and ready for use!** ✓

Next: Deploy on actual bins and monitor via ThingSpeak!
