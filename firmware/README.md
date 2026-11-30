# Panduan Firmware (`firmware/`)

Folder ini berisi 3 tahap kode program untuk purwarupa kipas meja otomatis berbasis PID:
1. `01_test_sensor/` — Uji pembacaan suhu dari sensor DHT22.
2. `02_test_pwm/` — Uji pengaturan kecepatan kipas DC 12V melalui sinyal PWM.
3. `03_pid_fan_control/` — Program utama kontrol *close loop* PID + PWM.

---

## Catatan Penting Sebelum Upload

- **Wajib install library DHT terlebih dahulu:** Di Arduino IDE (*Library Manager*), pastikan library **DHT sensor library** (oleh Adafruit) beserta **Adafruit Unified Sensor** sudah terpasang sebelum meng-*compile* `01_test_sensor` dan `03_pid_fan_control`.
- **Angka PID & batas bawah PWM masih nilai awal:** Pada `03_pid_fan_control`, nilai `kp`, `ki`, `kd`, dan `PWM_MIN_ACTIVE` masih berupa acuan awal. Saat perangkat sudah dirakit di Minggu 1–2:
  1. Tentukan nilai `PWM_MIN_ACTIVE` terlebih dahulu dari hasil uji `02_test_pwm` (batas PWM terendah saat kipas berputar halus tanpa macet/berdengung).
  2. Lakukan *tuning* `kp`, `ki`, dan `kd` sedikit demi sedikit, lalu catat setiap perubahan dan responnya di `docs/skenario-uji.md`.
