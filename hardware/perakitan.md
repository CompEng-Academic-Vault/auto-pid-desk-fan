# Panduan Perakitan Bertahap (`perakitan.md`)

Dokumen ini berisi urutan langkah perakitan rangkaian elektronika, pengujian dasar, hingga pemasangan mekanika dudukan untuk purwarupa **Kipas Meja Otomatis Berbasis Kontrol PID**.

> **Acuan Pendamping:** Pastikan sambungan pin mengikuti `hardware/pinout.md`, daftar komponen mengikuti `hardware/komponen.md`, dan pencatatan hasil pengujian dicatat pada `docs/skenario-uji.md`.

---

## Tahap 1: Rakit Rangkaian Sinyal & Sensor di Breadboard

Sebelum menyalakan daya 12V, pasang terlebih dahulu jalur kontrol dan sensor sesuai `hardware/pinout.md`:

### 1.1 Pasang Sensor DHT22 (3 Pin)
- Pin `VCC` / `+` → `5V` Arduino Uno
- Pin `DATA` / `OUT` / `S` → Pin **`D2`** Arduino Uno (`#define DHTPIN 2`)
- Pin `GND` / `-` → `GND` Arduino Uno (di jalur *breadboard*)

### 1.2 Pasang Modul MOSFET IRF520 (Sisi Sinyal)
- Pin `SIG` / `PWM` → Pin **`D9`** Arduino Uno (`FAN_PWM_PIN = 9`)
- Pin `VCC` → `5V` Arduino Uno *(cek label PCB modul masing-masing)*
- Pin `GND` → `GND` Arduino Uno *(wajib terhubung ke `GND` bersama)*

---

## Tahap 2: Rakit Jalur Daya 12V Khusus Kipas (Terpisah dari 5V Arduino)

Jalur kipas 12V mengambil tenaga dari **Adaptor DC 12V 2A** melalui **Jack DC Female Terminal Block**, bukan dari pin `5V` Arduino:

### 2.1 Dari Jack DC Female Terminal Block ke MOSFET IRF520
- Terminal `+` → *(opsional disisipi saklar On/Off 2 pin)* → Terminal input `+` / `VIN` MOSFET IRF520
- Terminal `-` → Terminal input `GND` MOSFET IRF520 **dan** disatukan ke jalur `GND` Arduino Uno (**Common Ground**)

### 2.2 Dari MOSFET IRF520 ke Kipas DC 12V
- Terminal output `V+` → Kabel **merah (`+`)** kipas DC 12V
- Terminal output `V-` → Kabel **hitam (`-`)** kipas DC 12V

---

## Tahap 3: Cek Checklist Sebelum Colok Daya & Upload Kode

### 3.1 Checklist Keamanan Kelistrikan
Pastikan empat poin berikut aman sebelum adaptor 12V dicolokkan dan program dijalankan:
- [ ] Daya kipas 12V **tidak** diambil dari pin `5V` Arduino.
- [ ] **Common Ground** (`-` adaptor, `GND` MOSFET, dan `GND` Arduino) sudah saling terhubung.
- [ ] Polaritas `+` dan `-` pada terminal *Jack DC*, MOSFET, dan kabel kipas tidak terbalik.
- [ ] Kabel sinyal PWM masuk ke pin **`D9`**.

### 3.2 Urutan Pengetesan Kode (`firmware/`)
1. **Uji Sensor (`01_test_sensor.ino`):** Hubungkan kabel USB Arduino Uno ke laptop, *upload* `01_test_sensor.ino`, lalu periksa apakah nilai suhu (°C) dan kelembapan (%) terbaca normal di *Serial Monitor*.
2. **Uji PWM Kipas (`02_test_pwm.ino`):** *Upload* `02_test_pwm.ino`, colokkan adaptor 12V, lalu uji nilai PWM bertahap (`0` → `50` → `80` → `150` → `255`) untuk mencatat batas PWM terendah saat kipas berputar mulus (`PWM_MIN_ACTIVE`).
3. **Uji Kontrol PID (`03_pid_fan_control.ino`):** Setelah kedua pengujian dasar berjalan lancar, perbarui nilai `PWM_MIN_ACTIVE` lalu *upload* `03_pid_fan_control.ino` untuk memulai uji *close-loop* dan *tuning* PID.

---

## Tahap 4: Pasang Mekanika Dudukan Kipas (`Baut & Mur M4 × 40 mm` + 2 Siku L)

Setelah rangkaian elektronika terbukti bekerja normal di meja:

1. **Tumpuk susunan kipas:** Susun **Grill Depan + Kipas DC 12V (`120 × 120 × 25 mm`) + Grill Belakang**.
2. **Kunci 2 sudut atas:** Masukkan 2 set **Baut & Mur M4 (40 mm)** pada lubang baut bagian atas lalu kencangkan murnya.
3. **Pasang 2 Plat Siku L di 2 sudut bawah:** Selipkan **1 Plat Siku L** (`3 × 3 cm`) di lubang baut kiri bawah dan **1 Plat Siku L** di lubang baut kanan bawah (posisi kaki tegaknya menempel/sejajar dengan bodi kipas dan kaki alasnya mengarah ke bawah), lalu kunci dengan sisa 2 set **Baut & Mur M4 (40 mm)**.
4. **Kunci ke tutup boks:** Pasang atau tempel kaki bawah kedua siku L ke atas tutup **Box Proyek Elektronik** agar kipas berdiri tegak 90° menghadap ke depan.

---

## Tahap 5: Rapikan ke Dalam Box Proyek Elektronik & Atur Posisi Sensor

- **Di dalam boks:** Tata **Arduino Uno**, **Breadboard 400 titik**, dan **MOSFET IRF520** di dalam kotak proyek (gunakan *double tape foam* atau penahan agar tidak bergeser saat boks dipindahkan), serta rapikan jalur kabel menuju saklar *On/Off* dan *Jack DC*.
- **Di luar boks:** Keluarkan kabel sensor **DHT22** secukupnya dan letakkan sensor di area udara meja sekitar **15–25 cm** dari hembusan/area uji (tidak menempel langsung ke bodi motor kipas), lalu ulangi skenario uji yang tercatat di `docs/skenario-uji.md`.
