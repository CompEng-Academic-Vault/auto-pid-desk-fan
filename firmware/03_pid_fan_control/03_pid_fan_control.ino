#include <DHT.h>

// --- Konfigurasi Pin ---
#define DHTPIN 2
#define DHTTYPE DHT22
const int FAN_PWM_PIN = 9;

DHT dht(DHTPIN, DHTTYPE);

// --- Parameter Kontrol PID (Awal / Draft untuk Tuning) ---
float setpoint = 26.0; // Target suhu nyaman (°C)
float kp = 25.0;       // Penguatan proporsional
float ki = 1.5;        // Penguatan integral
float kd = 5.0;        // Penguatan derivatif

// Batas aman PWM kipas (0 - 255)
const int PWM_MIN_ACTIVE = 70; // Sesuaikan saat uji 02_test_pwm agar kipas tidak macet
const int PWM_MAX = 255;

// --- Variabel Status PID ---
float integralTerm = 0.0;
float prevError = 0.0;
float prevSuhu = 0.0;
bool firstRun = true;

unsigned long lastLoopTime = 0;
const unsigned long loopInterval = 2000; // Interval kontrol 2 detik (2.0 s)

float computePID(float currentTemp, float dtSeconds) {
  // Untuk pendinginan (kipas): jika suhu > setpoint, error positif -> angin naik
  float error = currentTemp - setpoint;

  // 1. Komponen Proporsional (P)
  float pOut = kp * error;

  // 2. Komponen Integral (I) + pembatas anti-windup sederhana
  integralTerm += error * dtSeconds;
  integralTerm = constrain(integralTerm, -50.0, 50.0);
  float iOut = ki * integralTerm;

  // 3. Komponen Derivatif (D)
  float derivative = 0.0;
  if (!firstRun && dtSeconds > 0.0) {
    derivative = (error - prevError) / dtSeconds;
  }
  float dOut = kd * derivative;

  prevError = error;
  prevSuhu = currentTemp;
  firstRun = false;

  float rawOutput = pOut + iOut + dOut;

  // Jika suhu sudah di bawah atau sama dengan setpoint dan output kecil, matikan kipas
  if (rawOutput <= 0.0) {
    return 0.0;
  }

  // Terapkan batas bawah PWM aktif supaya kipas tidak sekadar berdengung/macet
  float finalPwm = max(rawOutput, (float)PWM_MIN_ACTIVE);
  return constrain(finalPwm, 0.0, (float)PWM_MAX);
}

void setup() {
  pinMode(FAN_PWM_PIN, OUTPUT);
  analogWrite(FAN_PWM_PIN, 0);

  dht.begin();
  Serial.begin(9600);
  lastLoopTime = millis();

  Serial.println("=== Sistem Kendali Kipas Meja PID Siap ===");
  Serial.print("Setpoint: ");
  Serial.print(setpoint, 1);
  Serial.println(" C");
}

void loop() {
  unsigned long now = millis();
  unsigned long elapsedMs = now - lastLoopTime;

  if (elapsedMs >= loopInterval) {
    float dt = elapsedMs / 1000.0;
    lastLoopTime = now;

    float suhu = dht.readTemperature();
    if (isnan(suhu)) {
      Serial.println("Peringatan: pembacaan suhu gagal (NaN), melewati siklus ini.");
      return;
    }

    int pwmOutput = (int)round(computePID(suhu, dt));
    analogWrite(FAN_PWM_PIN, pwmOutput);

    // Log data ke Serial Monitor untuk memudahkan pencatatan & tuning
    Serial.print("Suhu: ");
    Serial.print(suhu, 1);
    Serial.print(" C | Target: ");
    Serial.print(setpoint, 1);
    Serial.print(" C | Error: ");
    Serial.print(suhu - setpoint, 1);
    Serial.print(" | PWM: ");
    Serial.println(pwmOutput);
  }
}
