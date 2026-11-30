#include <DHT.h>

#define DHTPIN 2       // Pin DATA DHT22 terhubung ke D2 Arduino Uno
#define DHTTYPE DHT22  // Tipe sensor DHT22

DHT dht(DHTPIN, DHTTYPE);

unsigned long lastReadTime = 0;
const unsigned long readInterval = 2000; // DHT22 ideal dibaca tiap ~2 detik

void setup() {
  Serial.begin(9600);
  dht.begin();
  Serial.println("=== Uji Baca Sensor DHT22 ===");
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - lastReadTime >= readInterval) {
    lastReadTime = currentMillis;

    float suhu = dht.readTemperature();     // Dalam satuan Celsius (°C)
    float kelembapan = dht.readHumidity();  // Opsional: kelembapan (%)

    if (isnan(suhu) || isnan(kelembapan)) {
      Serial.println("Gagal membaca DHT22! Cek kabel VCC, DATA, dan GND.");
      return;
    }

    Serial.print("Suhu: ");
    Serial.print(suhu, 1);
    Serial.print(" C | Kelembapan: ");
    Serial.print(kelembapan, 1);
    Serial.println(" %");
  }
}
