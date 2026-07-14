# PharmaGuard — Build Guide

## Part 1: Simulate in Tinkercad Circuits

1. Go to tinkercad.com > Circuits > Create new Circuit.
2. Drag in these components:
   - **ESP32** (search "ESP32" in the component panel)
   - **DHT11** temperature/humidity sensor (basic or breakout module)
   - **LED**
   - **Resistor** (set to 220 ohm)
3. Wire it up:
   - DHT11 VCC -> ESP32 3V3
   - DHT11 GND -> ESP32 GND
   - DHT11 OUT -> ESP32 GPIO 4
   - LED anode -> resistor -> ESP32 GPIO 2
   - LED cathode -> ESP32 GND
4. Click **Code** > switch to **Text** mode, paste in `1_tinkercad_simulation.ino`.
5. In Tinkercad's library panel (the "+" next to Code), add **"DHT sensor library"**.
6. Click **Start Simulation**. Click the DHT11 component and drag its
   temperature slider above 30°C — watch the LED turn on and the Serial
   Monitor print a `WARNING` status and JSON payload.

Note: Tinkercad can't make real network calls, so the Wi-Fi/HTTP part
isn't simulated here — this stage only proves the sensor + alarm logic.

## Part 2: Build It Physically

### Parts needed
- ESP32 dev board
- DHT11 sensor (module with 3 pins is easiest — has a built-in pull-up)
- LED + 220 ohm resistor
- Breadboard + jumper wires
- USB cable
- Laptop (runs Flask + MySQL)

### Wiring
Identical to the Tinkercad circuit above. If you use a bare 4-pin DHT11
(not a breakout module), add a 4.7k–10k ohm resistor between the DATA
pin and VCC.

### Software setup
1. Install **Arduino IDE**, then add the ESP32 board package:
   File > Preferences > Additional Board Manager URLs:
   `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   Then Tools > Board > Boards Manager > search "esp32" > Install.
2. Library Manager: install **"DHT sensor library"** by Adafruit (accept
   the "Adafruit Unified Sensor" dependency prompt).
3. On your laptop:
   ```
   pip install flask mysql-connector-python
   mysql -u root -p < schema.sql
   python app.py
   ```
4. Find your laptop's local IP address (`ipconfig` on Windows, `ifconfig`
   or `ip addr` on Mac/Linux) — something like `192.168.1.100`.
5. Open `2_esp32_physical.ino`, set:
   - `ssid` / `password` to your Wi-Fi
   - `serverUrl` to `http://<your-laptop-IP>:5000/api/readings`
6. Connect the ESP32 via USB, select the right board + port in Arduino
   IDE, and upload.
7. Open the Serial Monitor (115200 baud) to confirm Wi-Fi connects and
   HTTP responses come back as `200`.
8. On your laptop, open `http://localhost:5000` in a browser to see the
   live dashboard.

### Testing the alarm
Warm the DHT11 gently (breath, hairdryer on low, cup of warm water
nearby — don't touch it directly to a heat source) until the reading
passes 30°C. The LED should light up and the dashboard should switch
to a WARNING status.

### Troubleshooting
- **ESP32 won't connect to Wi-Fi**: double check SSID/password, and
  that it's a 2.4GHz network (ESP32 doesn't support 5GHz).
- **HTTP response code -1**: laptop and ESP32 aren't on the same
  network, wrong IP, or your firewall is blocking port 5000.
- **DHT read failures**: check wiring, and that you're using `DHT11`
  (not `DHT22`) in the `#define DHTTYPE` line.
