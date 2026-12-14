#include <DHT.h>

// --- KONFIGURASI PIN ---
#define DHTPIN 2          // Pin DATA DHT22 -> Pin D2 Arduino Uno
#define DHTTYPE DHT22     // Tipe sensor DHT22
#define FAN_PWM_PIN 9     // Pin SIG/PWM MOSFET IRF520 -> Pin D9 (~PWM) Arduino Uno

DHT dht(DHTPIN, DHTTYPE);

// --- PARAMETER TARGET & PENALAAN PID STANDAR (ISA) ---
// u(t) = Kp * [ e(t) + (1/Ti)*integral(e)dt + Td*(dy/dt) ]
float setpoint = 29.0;    // Target suhu r(t) dalam derajat Celcius
double Kp = 65.0;         // Proportional Gain tinggi agar penurunan PWM langsung terasa
double Ti = 60.0;         // Integral Time (detik) disesuaikan dengan konstanta waktu termal
double Td = 3.0;          // Derivative Time (detik) sebagai rem prediktif saat suhu turun

// Konversi otomatis ke bentuk paralel (Ki dan Kd)
double Ki = (Ti > 0.0) ? (Kp / Ti) : 0.0;
double Kd = Kp * Td;

// --- FILTER, ANTI-WINDUP & KOMPENSASI DEADZONE ---
const double ALPHA_D = 0.65;     // Filter Low-Pass meredam lompatan kuantisasi 0.1 C DHT22
const double I_MAX = 20.0;       // Plafon kontribusi Integral agar tidak tertahan lama
const int PWM_MIN_ACTIVE = 65;   // Batas minimum PWM agar kipas DC 12V berputar mulus

// --- VARIABEL INTERNAL PID DISKRIT ---
double integral = 0.0;
double lastError = 0.0;
double lastSuhu = NAN;
double filteredD = 0.0;
unsigned long lastTime = 0;
const unsigned long SAMPLE_TIME_MS = 2000; // Waktu sampling Ts = 2.0 detik

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(FAN_PWM_PIN, OUTPUT);
  analogWrite(FAN_PWM_PIN, 0);
}

void loop() {
  unsigned long now = millis();

  if (now - lastTime >= SAMPLE_TIME_MS) {
    double dt = (now - lastTime) / 1000.0; // Selang waktu cuplik Ts (detik)
    lastTime = now;

    // 1. Baca variabel proses y[k] (suhu aktual dari DHT22)
    float suhu = dht.readTemperature();
    if (isnan(suhu)) {
      Serial.println("Gagal membaca sensor DHT22!");
      return;
    }

    if (isnan(lastSuhu)) {
      lastSuhu = suhu;
    }

    // 2. Hitung Error: e[k] = y[k] - r[k] (sistem pendingin)
    double error = suhu - setpoint;

    // 3. Komponen Proportional (P)
    double P = Kp * error;

    // 4. Komponen Derivative (D): Derivative on Measurement + Low-Pass Filter
    double rawD = Kd * ((suhu - lastSuhu) / dt);
    filteredD = (ALPHA_D * filteredD) + ((1.0 - ALPHA_D) * rawD);
    double D = filteredD;

    // 5. Komponen Integral (I): Trapezoidal (Tustin) + Anti-Windup & Unidirectional Decay
    if (error < 0.0) {
      // Suhu sudah lebih dingin dari target: kosongkan integral agar tidak overcooling
      integral = 0.0;
    } else if (error == 0.0) {
      // Tepat di setpoint: luruskan sisa integral perlahan agar tidak tertahan
      integral *= 0.5;
    } else {
      double deltaIntegral = 0.5 * (error + lastError) * dt;
      double candidateIntegral = integral + deltaIntegral;
      double maxIntegral = (Ki > 0.0) ? (I_MAX / Ki) : 0.0;
      candidateIntegral = constrain(candidateIntegral, 0.0, maxIntegral);

      double candidateOutput = P + (Ki * candidateIntegral) + D;
      if (candidateOutput <= 255.0 || deltaIntegral < 0.0) {
        integral = candidateIntegral;
      }
    }
    double I = Ki * integral;

    // 6. Total Sinyal Kendali PID & Saturasi Aktuator [0, 255]
    double outputPID = P + I + D;
    int pwmOutput = constrain((int)round(outputPID), 0, 255);

    // 7. Linearisasi Deadzone Kipas DC 12V
    if (pwmOutput > 0) {
      pwmOutput = map(pwmOutput, 1, 255, PWM_MIN_ACTIVE, 255);
    }

    // Simpan state iterasi berikutnya
    lastError = error;
    lastSuhu = suhu;

    // 8. Kirim sinyal PWM ke MOSFET IRF520
    analogWrite(FAN_PWM_PIN, pwmOutput);

    // 9. Cetak data untuk Serial Monitor / Serial Plotter
    Serial.print("Setpoint:");
    Serial.print(setpoint);
    Serial.print(",Suhu:");
    Serial.print(suhu);
    Serial.print(",PWM:");
    Serial.println(pwmOutput);
  }
}
