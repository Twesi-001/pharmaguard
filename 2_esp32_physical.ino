/*
  PHARMAGUARD - PHYSICAL HARDWARE VERSION
  ----------------------------------------
  Use this sketch on the REAL ESP32 board, once your circuit is wired
  exactly like the Tinkercad version. This adds real Wi-Fi + an HTTP
  POST to your Flask server on the same network.

  WIRING (identical to Tinkercad):
    DHT11  VCC  -> ESP32 3V3
    DHT11  GND  -> ESP32 GND
    DHT11  OUT  -> ESP32 GPIO 4  (add a 4.7k-10k pull-up resistor
                    between OUT and VCC if using a bare DHT11,
                    not needed if using a 3-pin breakout module)
    LED    Anode  -> 220 ohm resistor -> ESP32 GPIO 2
    LED    Cathode -> ESP32 GND

  LIBRARIES (Arduino IDE > Library Manager):
    - "DHT sensor library" by Adafruit (+ its "Adafruit Unified Sensor" dependency)
    - WiFi.h and HTTPClient.h ship with the ESP32 board package

  BEFORE UPLOADING:
    1. Install the ESP32 board package in Arduino IDE
       (File > Preferences > Additional Board URLs:
        https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json)
    2. Set ssid / password below to your Wi-Fi network.
    3. Run app.py on your laptop first, find your laptop's IP address
       (ipconfig on Windows / ifconfig on Mac-Linux) and put it in serverUrl.
       Your ESP32 and laptop must be on the SAME Wi-Fi network.
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11
#define LEDPIN 2
#define TEMP_THRESHOLD 30.0

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* serverUrl = "http://192.168.1.100:5000/api/readings"; // <- replace with your laptop's IP

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  pinMode(LEDPIN, OUTPUT);
  dht.begin();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    delay(2000);
    return;
  }

  String status = (temperature > TEMP_THRESHOLD) ? "WARNING" : "NORMAL";
  digitalWrite(LEDPIN, temperature > TEMP_THRESHOLD ? HIGH : LOW);

  Serial.printf("Temp: %.1f C | Humidity: %.1f %% | %s\n", temperature, humidity, status.c_str());

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    String payload = "{\"temperature\":" + String(temperature) +
                      ",\"humidity\":" + String(humidity) +
                      ",\"status\":\"" + status + "\"}";

    int httpResponseCode = http.POST(payload);
    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);
    http.end();
  } else {
    Serial.println("WiFi disconnected, reconnecting...");
    WiFi.reconnect();
  }

  delay(5000); // send a reading every 5 seconds
}
