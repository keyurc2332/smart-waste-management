# 📦 Bill of Materials (BOM)

**Smart Waste Management System - Component List**

---

## Electronics Components

### Essential Components

| # | Component | Quantity | Specifications | Cost (₹) | Notes |
|---|-----------|----------|-----------------|----------|-------|
| 1 | ESP8266 NodeMCU | 1 | 12E Module, 4MB Flash | 400-500 | Main controller |
| 2 | HC-SR04 Ultrasonic | 1 | 5V, ±1cm accuracy | 150-200 | Distance sensor |
| 3 | USB Cable | 1 | Micro USB, 2A | 100 | Programming |
| 4 | Power Adapter | 1 | 5V/2A USB | 300-500 | Power supply |
| 5 | Breadboard | 1 | 830-pin | 100 | Circuit assembly |
| 6 | Jumper Wires | 40+ | M-M, M-F dupont | 50 | Connections |

### Resistors & Capacitors

| Component | Value | Quantity | Cost (₹) | Purpose |
|-----------|-------|----------|----------|---------|
| Resistor | 470Ω | 1 | 5 | Voltage divider |
| Resistor | 1kΩ | 1 | 5 | Voltage divider |
| Resistor | 10kΩ | 2 | 10 | Pull-up resistors |
| Capacitor | 100µF | 1 | 10 | Smoothing |
| Capacitor | 10µF | 1 | 5 | Decoupling |

### Optional Add-ons

| Component | Quantity | Cost (₹) | Purpose |
|-----------|----------|----------|---------|
| LED (Red) | 1 | 10 | Status indicator |
| Push Button | 1 | 10 | Reset function |
| PCB Board | 1 | 50 | Permanent circuit |
| 3D Printed Case | 1 | 100 | Protection |
| GPS Module (Neo-6M) | 1 | 800-1000 | Future enhancement |
| GSM Module (SIM900) | 1 | 1500 | Alternative connectivity |

---

## Structural Components

| Item | Size | Quantity | Cost (₹) | Notes |
|------|------|----------|----------|-------|
| Aluminum angle | 20x20x2mm | 4 pieces | 100 | Mounting brackets |
| Stainless steel bolt | M3x10 | 8 | 20 | Fasteners |
| Plastic enclosure | 10x7x5cm | 1 | 200-300 | Weatherproof case |
| Cable glands | M20 | 2 | 50 | Wire entry |
| Silicone sealant | - | 1 | 100 | Waterproofing |
| Velcro strips | - | 1 | 50 | Cable management |

---

## Cost Breakdown

### Minimal Setup (Budget)
```
ESP8266 NodeMCU      ₹450
HC-SR04 Sensor       ₹180
USB Cable            ₹100
Power Adapter        ₹350
Breadboard           ₹100
Jumper Wires         ₹50
Resistors/Capacitors ₹50
─────────────────────────
TOTAL:             ₹1,280
```

### Complete Setup (Recommended)
```
Electronics (above)           ₹1,280
Enclosure & Mounting          ₹350
Status LED & Button           ₹20
Sealant & Cables              ₹150
─────────────────────────────
TOTAL:                      ₹1,800
```

### Professional Setup (Full Features)
```
Complete Setup (above)        ₹1,800
GPS Module (Optional)         ₹900
GSM Module (Optional)         ₹1,500
Multiple Sensors (4 bins)     ₹720
3D Printed Parts              ₹500
─────────────────────────────
TOTAL:                      ₹5,420
```

---

## Source/Vendor Information

### Popular Vendors in India

**Electronics:**
- Amazon.in - Wide variety, quick delivery
- Flipkart - ESP8266 + sensors bundles
- AliExpress - Budget option (15-20 days)
- ElectronicsComp - Local, instant availability
- RoboElement - Robotics focused

**Local Shops:**
- Lajpat Rai Market, Delhi
- Mumbai Electronics Market
- Bangalore Electronics City

---

## Specifications Summary

### ESP8266 NodeMCU
```
Processor:     Xtensa 32-bit
CPU Frequency: 80/160 MHz
RAM:           160 KB
Flash:         4 MB
WiFi:          802.11 b/g/n
USB:           Micro-USB
Pins:          30 GPIO
Power:         3.3V logic, 5V tolerant
```

### HC-SR04 Ultrasonic Sensor
```
Voltage:       5V DC
Current:       15mA max
Frequency:     40kHz
Detection Range: 2cm to 400cm
Accuracy:      ±1cm
Angle:         15°
```

---

## Assembly Tips

✅ **Best Practices:**
- Buy from trusted vendors
- Check component quality before assembly
- Use voltage divider for ECHO pin (important!)
- Solder connections securely
- Test each component individually
- Use heat-shrink tubing for insulation

⚠️ **Important:**
- ESP8266 uses 3.3V logic (not 5V tolerant on all pins)
- ECHO pin MUST have voltage divider (5V→3.3V)
- Use quality USB cable for stable power
- Keep WiFi antenna away from sensors
- Waterproof the final installation

---

## Pre-assembled Kits

### Option 1: DIY Kit
Components: Individual components  
Cost: ₹1,200-1,500  
Assembly Time: 2-3 hours  
Difficulty: Medium  

### Option 2: Pre-soldered Module
Components: Pre-assembled PCB + housing  
Cost: ₹2,500-3,500  
Assembly Time: 30 minutes  
Difficulty: Easy  

### Option 3: Industrial Grade
Components: Waterproof, industrial sensors  
Cost: ₹5,000+  
Assembly Time: Minimal  
Difficulty: Easy  

---

## Procurement Timeline

```
Week 1:
├─ Order components online
├─ Prepare workspace
└─ Review documentation

Week 2:
├─ Components arrive
├─ Test each component
└─ Begin assembly

Week 3:
├─ Complete assembly
├─ Upload code
└─ Test all functions

Week 4:
├─ Field testing
├─ Calibration
└─ Deployment ready
```

---

## Recycling & Sustainability

♻️ **Recyclable:**
- Copper wires
- Aluminum brackets
- PCB boards
- Plastic cases

🌱 **Sustainable:**
- Buy local when possible
- Choose quality to reduce replacements
- Properly dispose of old electronics
- Use rechargeable batteries

---

## Warranty & Support

- **ESP8266:** 1 year manufacturer warranty
- **Sensor:** 6 months from vendor
- **Cables:** Typically no warranty
- **Enclosure:** 3-6 months

---

**Total Project Cost: ₹1,500 - ₹2,000**

**Estimated Payback: 6-12 months** (from fuel savings alone)

