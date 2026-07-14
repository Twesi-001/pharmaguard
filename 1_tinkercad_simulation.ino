/*
  PHARMAGUARD - TINKERCAD SIMULATION VERSION
  ------------------------------------------
  Use this sketch INSIDE Tinkercad Circuits.

  Tinkercad's ESP32 simulator cannot make real HTTP requests to an
  external server, so this version proves out the sensing + alarm logic
  and prints the exact JSON payload that the physical version will send.
  Watch it in the Serial Monitor (bottom right of the Tinkercad editor).

  WIRING IN TINKERCAD:
    DHT11  VCC  -> ESP32 3V3
    DHT11  GND  -> ESP32 GND
    DHT11  OUT  -> ESP32 GPIO 4
    LED    Anode (long leg)  -> 220 ohm resistor -> ESP32 GPIO 2
    LED    Cathode (short leg) -> ESP32 GND

  LIBRARIES (add via Tinkercad's "Code" > library search, or the
  built-in DHT sensor library if using their block/text editor):
    - "DHT sensor library" by Adafruit
*/

#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11
#define LEDPIN 2
#define TEMP_THRESHOLD 30.0   // degrees C, matches the proposal's Section 3.1

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  pinMode(LEDPIN, OUTPUT);
  dht.begin();
  Serial.println("PharmaGuard simulation starting...");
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

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" C  |  Humidity: ");
  Serial.print(humidity);
  Serial.print(" %  |  Status: ");
  Serial.println(status);

  // This is the exact payload the real ESP32 will POST to Flask:
  Serial.print("  -> JSON payload: {\"temperature\":");
  Serial.print(temperature);
  Serial.print(",\"humidity\":");
  Serial.print(humidity);
  Serial.print(",\"status\":\"");
  Serial.print(status);
  Serial.println("\"}");

  delay(3000);
}
