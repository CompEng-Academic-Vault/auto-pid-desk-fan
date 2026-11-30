const int FAN_PWM_PIN = 9; // Pin PWM (~) ke pin SIG/PWM modul MOSFET IRF520

void setup() {
  pinMode(FAN_PWM_PIN, OUTPUT);
  analogWrite(FAN_PWM_PIN, 0);

  Serial.begin(9600);
  Serial.println("=== Uji Kecepatan Kipas DC 12V (PWM 0 - 255) ===");
  Serial.println("Ketik angka 0 - 255 di Serial Monitor lalu tekan Enter.");
}

void loop() {
  if (Serial.available() > 0) {
    int pwmValue = Serial.parseInt();

    // Bersihkan karakter newline/sisa buffer serial
    while (Serial.available() > 0) {
      Serial.read();
    }

    if (pwmValue >= 0 && pwmValue <= 255) {
      analogWrite(FAN_PWM_PIN, pwmValue);
      Serial.print("Set PWM ke: ");
      Serial.println(pwmValue);
    } else {
      Serial.println("Masukkan angka di rentang 0 sampai 255.");
    }
  }
}
