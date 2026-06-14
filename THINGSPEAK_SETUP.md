# 🌐 ThingSpeak Cloud Configuration Guide

**Complete setup for ThingSpeak integration**

---

## Step 1: Create ThingSpeak Account

1. Visit: https://thingspeak.com
2. Click **"Create Account"** or **"Sign Up"**
3. Enter email and password
4. Verify email address
5. You now have a ThingSpeak account

---

## Step 2: Create New Channel

1. Log in to your ThingSpeak account
2. Click **"Channels"** → **"My Channels"**
3. Click **"New Channel"**
4. Fill in these details:

```
Channel Name: Smart Waste Bin Monitoring
Description: Real-time bin fill level monitoring for waste management

Field 1 Name: Bin_Fill_Level
Field 1 Unit: %

Field 2 Name: Distance_Measurement
Field 2 Unit: cm

Field 3 Name: Bin_Status
Field 3 Unit: Status

Field 4 Name: WiFi_Signal
Field 4 Unit: dBm
```

5. **Uncheck:** "Make this channel private" (for public viewing)
6. Click **"Save Channel"**

---

## Step 3: Get Your Credentials

### Channel ID
1. Open your created channel
2. Look at browser URL: `https://thingspeak.com/channels/XXXXX`
3. **XXXXX** is your Channel ID

### API Keys
1. Click **"API Keys"** tab
2. Copy your **Write API Key**
3. Copy your **Read API Key**

---

## Step 4: Configure in Arduino Code

Open `ESP8266_SmartWaste.ino` and update:

```cpp
// Line 30-32: Update with your credentials
unsigned long channelID = 2157633;           // Your Channel ID
const char* apiKey = "FXXXXXXXXXX";          // Your Write API Key
```

---

## Step 5: Verify ThingSpeak Connection

### Upload Code
```
1. Enter WiFi credentials
2. Enter Channel ID and API Key
3. Upload to ESP8266
4. Open Serial Monitor (115200 baud)
5. Check for "Sending to ThingSpeak... ✓ Success!"
```

### Check Dashboard
```
1. Go to your ThingSpeak channel
2. Refresh the page
3. Should see data points on graph
4. Update every 30-60 seconds
```

---

## Step 6: Visualizations

### Create Custom Widgets

**For Fill Level Graph:**
1. Click **"Add Visualization"**
2. Select **"Line Chart"**
3. Field: Bin_Fill_Level
4. Title: "Waste Bin Fill Percentage"
5. Set Y-axis max: 100

**For Status Gauge:**
1. Add **"Gauge"** visualization
2. Field: Bin_Fill_Level
3. Title: "Current Fill Level"
4. Min: 0, Max: 100

**For Status Indicator:**
1. Add **"Numeric Display"**
2. Field: Distance_Measurement
3. Title: "Distance from Bin Top"

---

## Step 7: Public Sharing

### Share Your Dashboard
1. Click **"Share"** button
2. Select **"Public View"**
3. Copy public link
4. Share with anyone

### Public URLs
```
Private View: https://thingspeak.com/channels/YOUR_CHANNEL_ID
Public View: https://thingspeak.com/channels/YOUR_CHANNEL_ID/public
```

---

## Troubleshooting

### Data Not Appearing?

**Check 1: WiFi Connection**
```cpp
// Serial Monitor should show:
// ✓ WiFi connected!
// IP Address: 192.168.x.x
```

**Check 2: API Key**
- Verify exact copy (no extra spaces)
- Use Write API Key (not Read)
- Key should be ~16 characters

**Check 3: Channel Configuration**
- Verify Channel ID matches
- Check if channel is active
- Review field names match code

### Slow Updates?

- Default: Update every 30 seconds
- To change: Edit MEASUREMENT_INTERVAL in code
- Minimum 15 seconds recommended for ThingSpeak free tier

### API Errors?

| Error | Cause | Solution |
|-------|-------|----------|
| 401 | Wrong API Key | Copy correct key from channel |
| 403 | Rate limited | Wait 15 seconds between updates |
| 404 | Invalid Channel | Check Channel ID |
| 500 | Server error | Check WiFi, retry |

---

## Advanced Features

### React Rules (Alerts)

1. Click **"React"** tab
2. Create reaction:
```
If Bin_Fill_Level > 85
Then send Slack/Twilio message
"Bin XYZ is full!"
```

### Export Data

1. Click **"Data Export"**
2. Select date range
3. Download as CSV
4. Use for analysis

### API Endpoints

```
Write: POST https://api.thingspeak.com/update
Read: GET https://api.thingspeak.com/channels/CHANNEL_ID/feeds.json

Example:
api.thingspeak.com/update?api_key=KEY&field1=VALUE
```

---

## Best Practices

✅ **DO:**
- Keep API keys private/secure
- Update every 15-60 seconds
- Use meaningful field names
- Monitor system regularly
- Archive old data

❌ **DON'T:**
- Share API key publicly
- Update more than every 15 sec (rate limited)
- Store passwords in code
- Expose credentials in repositories
- Leave channel inactive

---

## ThingSpeak Plan Comparison

| Feature | Free | Pro |
|---------|------|-----|
| Channels | 4 | Unlimited |
| Followers | 1 | Unlimited |
| Fields | 8 | 8 |
| Tweets | Yes | Yes |
| Webhooks | Yes | Yes |
| Cost | Free | $80/month |

---

For more help: https://www.mathworks.com/help/thingspeak/
