# Purwarupa Kipas Meja Otomatis dengan Pengaturan Kecepatan Putar Berbasis PID Guna Menjaga Kestabilan Suhu Ruangan

Repositori dokumentasi, rancangan awal, kode, dan catatan pengujian proyek tugas besar mata kuliah **Sistem Kendali dan Mekanika** untuk tim beranggotakan **4 orang** (level *entry to beginner*) dengan target penyelesaian **3 minggu**.

---

## Latar Belakang Masalah
Kamar kost atau ruang belajar (terutama tanpa AC atau saat siang/sore hari) sering terasa gerah dan pengap sehingga menurunkan fokus. Sebaliknya, penggunaan kipas biasa sering membuat suhu terasa terlalu dingin pada malam atau dini hari, sehingga pengguna harus bolak-balik mengatur level kecepatan secara manual.

---

## Konsep Sistem (*Close Loop* + PID)
Alih-alih sekadar menyalakan atau mematikan kipas (*on/off*), sistem ini menggunakan kontrol **PID** dalam skema **loop tertutup (*closed loop*)** untuk mengatur kecepatan putaran kipas secara bertahap melalui sinyal **PWM**:
- **Setpoint:** Suhu target nyaman yang ditentukan pada program (misalnya $26^\circ\text{C}$).
- **Sensor (Feedback):** Membaca suhu aktual di area meja/ruangan (misalnya menggunakan DHT22 atau DS18B20).
- **Error:** Selisih antara suhu target dan suhu terukur.
- **Kontrol PID + Aktuator PWM:** Mengatur kecepatan kipas DC secara halus—semakin tinggi suhu melampaui target, putaran kipas meningkat; saat mendekati target, putaran melambat bertahap agar tidak bising dan tidak berlebihan.

---

## Rancangan Komponen & Mekanika
- **Pengontrol:** Papan mikrokontroler (misalnya Arduino Uno) yang menjalankan loop kontrol PID.
- **Sensor:** Sensor suhu (DHT22 / DS18B20); opsional sensor kecepatan putar.
- **Aktuator & Daya:** Kipas DC 12V (tipe kipas duduk/meja) dengan modul driver PWM (MOSFET/L298N) dan catu daya 12V yang sesuai.
- **Mekanika & Casing:** Dudukan/rumah kipas meja tegak lurus mengarah ke depan dengan tombol utama *on/off* sederhana; perakitan awal difokuskan pada fungsi inti, lalu perapian dudukan/cover dilakukan bertahap sesuai waktu.

---

## Rencana Kerja (Target 3 Minggu)
1. **Minggu 1 — Rakit & Uji Mentah (Fungsionalitas Dulu):** Merakit sensor suhu, modul driver PWM, kipas DC 12V, dan mikrokontroler pada *breadboard* serta dudukan sementara; memastikan pembacaan suhu masuk dan kecepatan kipas dapat diatur lewat PWM.
2. **Minggu 2 — Implementasi & Tuning PID:** Mengimplementasikan algoritma PID, menetapkan *setpoint* suhu, serta menguji respon kecepatan kipas saat suhu dinaikkan/diturunkan (misalnya menggunakan sumber panas kecil seperti *hairdryer* atau lampu pijar saat pengujian).
3. **Minggu 3 — Perapian Dudukan, Pengujian & Dokumentasi:** Merapikan jalur kabel dan dudukan/rumah kipas (opsional *cover* jika waktu mencukupi), melakukan pengujian ulang yang terukur, serta menyiapkan bahan presentasi dan laporan.

---

## Pembagian Peran Tim (4 Orang)
- **Anggota 1:** Mekanika, dudukan kipas, dan perapian fisik/kabel.
- **Anggota 2:** Sensor suhu, *wiring*, dan kelistrikan/catu daya.
- **Anggota 3:** Pemrograman mikrokontroler, kontrol PWM, dan *tuning* PID.
- **Anggota 4:** Skenario pengujian, pencatatan data/grafik, dan dokumentasi/laporan.

---

## Struktur Isi Repo

```text
auto-pid-desk-fan/
├── README.md                 # Ringkasan konsep, pembagian peran, dan cara pakai
├── firmware/                 # Kode program mikrokontroler (Arduino/ESP32)
│   ├── 01_test_sensor/       # Kode uji baca suhu saja
│   ├── 02_test_pwm/          # Kode uji putaran kipas via PWM saja
│   └── 03_pid_fan_control/   # Kode utama kontrol PID + PWM
├── hardware/                 # Catatan rangkaian & komponen
│   ├── komponen.md           # Daftar komponen & estimasi harga
│   ├── pinout.md             # Catatan koneksi pin sensor, driver, kipas, daya
│   └── foto-rakitan/         # Foto bentuk mentah, dudukan, & hasil akhir
├── docs/                     # Catatan pengujian & bahan laporan
│   ├── sketsa-penempatan-fisik.jpg # sketsa prototype 
│   └── catatan-tim.md        # Langkah & hasil uji perubahan suhu / tuning PID serta Ringkasan progres mingguan (Minggu 1–3)
└── .gitignore                # Mengabaikan file sementara / sampah sistem
```
