#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11
#define LEDPIN 2
#define TEMP_THRESHOLD 30.0

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  pinMode(LEDPIN, OUTPUT);
  dht.begin();
  delay(1000);
  Serial.println("PharmaGuard physical build starting (Serial mode)...");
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

  // Print ONLY the JSON on its own line so Python can parse it easily
  String payload = "{\"temperature\":" + String(temperature) +
                    ",\"humidity\":" + String(humidity) +
                    ",\"status\":\"" + status + "\"}";

  Serial.println(payload);

  delay(5000);
}