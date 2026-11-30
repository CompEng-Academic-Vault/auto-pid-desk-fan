
# Daftar Komponen & Perlengkapan

Dokumen ini berisi rincian komponen utama, kelistrikan, mekanika, dan perlengkapan pendukung yang digunakan pada purwarupa **Kipas Meja Otomatis Berbasis Kontrol PID**.

> **Catatan Standar Ukuran:** Seluruh bagian mekanika kipas menggunakan standar dimensi **120 × 120 × 25 mm** (jarak antar lubang baut sudut **105 mm**) dengan pengunci **Baut & Mur M4 panjang 40 mm**.

---

## 1. Komponen Utama & Elektronika (Prioritas Utama)

| No | Nama Komponen | Spesifikasi Teknis | Jumlah | Kanal Belanja | Fungsi dalam Sistem |
| :---: | :--- | :--- | :---: | :---: | :--- |
| 1 | **Mikrokontroler** | Arduino Uno R3 + Kabel USB | 1 set | Offline | Pengendali utama untuk pembacaan suhu, kalkulasi PID, dan pembangkit sinyal PWM |
| 2 | **Sensor Suhu** | Modul Sensor DHT22 (versi PCB 3 pin) | 1 pcs | Offline | Membaca suhu udara aktual (°C) sebagai umpan balik (*feedback*) *close loop* |
| 3 | **Kipas DC (Aktuator)** | Kipas DC 12V *Brushless* ukuran **120 × 120 × 25 mm** (2 kabel: `+` merah, `-` hitam) | 1 pcs | Offline | Menghasilkan aliran udara pendingin yang kecepatannya diatur secara proporsional |
| 4 | **Modul Driver PWM** | Modul MOSFET IRF520 | 1 pcs | Offline | Mengatur kecepatan putaran kipas 12V berdasarkan sinyal PWM dari pin `D9` Arduino |
| 5 | **Adaptor Catu Daya** | Adaptor DC 12V 2A | 1 pcs | Offline | Suplai daya utama khusus untuk memutar kipas 12V agar tidak membebani pin Arduino |
| 6 | **Konektor Daya DC** | *Jack DC Female Terminal Block* (`+` dan `-`) | 1 pcs | Offline | Menghubungkan ujung adaptor 12V ke jalur rangkaian tanpa memotong kabel adaptor |
| 7 | **Saklar Utama** | Saklar *Rocker* / *Toggle* Mini *On/Off* 2 pin | 1 pcs | Offline | Memutus dan menyambungkan aliran daya utama secara fisik |
| 8 | **Breadboard** | *Breadboard* 400 titik (*half-size*) | 1 pcs | Offline | Papan rangkai jalur sinyal dan *common ground* tanpa perlu menyolder di tahap awal |
| 9 | **Kabel Jumper M-M** | *Male-to-Male* (panjang ±20 cm) | 1 paket (20 pcs) | Offline | Penghubung antar jalur di *breadboard* dan pin Arduino Uno |
| 10 | **Kabel Jumper M-F** | *Male-to-Female* (panjang ±20 cm) | 1 paket (20 pcs) | Offline | Penghubung pin modul sensor DHT22 dan MOSFET IRF520 ke Arduino / *breadboard* |

---

## 2. Komponen Mekanika & Dudukan (Prioritas Utama)

| No | Nama Komponen | Spesifikasi Teknis | Jumlah | Kanal Belanja | Fungsi dalam Sistem |
| :---: | :--- | :--- | :---: | :---: | :--- |
| 11 | **Box Proyek Elektronik** | Kotak plastik hitam proyek elektronika | 1 pcs | Offline | Wadah penyimpanan Arduino Uno, *breadboard*, MOSFET IRF520, sekaligus alas pemberat kipas |
| 12 | **Plat Besi Siku L** | Siku L besi ukuran **3 × 3 cm** (diameter lubang ~4,5 mm) | 2 pcs | Offline | Penopang sudut kiri & kanan bawah agar kipas berdiri tegak 90° di atas tutup *box* |
| 13 | **Baut & Mur M4** | Diameter M4, panjang **40 mm (4 cm)** | 4 set | Offline | Mengunci susunan *grill* depan + kipas 25 mm + *grill* belakang + plat siku L |
| 14 | **Grill Fan Besi** | *Metal Finger Guard* ukuran **12 × 12 cm** (120 × 120 mm) | 2 pcs | Online | Pelindung baling-baling sisi depan dan belakang kipas demi keamanan |

---

## 3. Komponen Pendukung / Opsional (`klo sempat`)

Digunakan pada Minggu 3 jika waktu perakitan masih mencukupi untuk mempermanenkan sambungan jalur sinyal:

| No | Nama Komponen | Spesifikasi Teknis | Jumlah | Kanal Belanja | Fungsi |
| :---: | :--- | :--- | :---: | :---: | :--- |
| 15 | **PCB Bolong** | PCB matriks berlubang ukuran standar | 1 pcs | Offline | Alternatif pengganti *breadboard* untuk sambungan permanen |
| 16 | **Timah & Flux Solder** | Kawat timah solder + pasta/minyak solder | 1 set | Offline | Perlengkapan menyolder jalur pada PCB bolong |

---

## 4. Ringkasan Estimasi Anggaran

- **Subtotal Prioritas Utama (Item 1–14):** ~Rp224.000 – Rp248.000 *(menyesuaikan harga riil toko)*
- **Subtotal Opsional / `klo sempat` (Item 15–16):** ~Rp20.000
- **Acuan Detail Harga & Status Beli:** Lihat lembar kerja *Google Sheet* tim pada tab `Purchasing List`.
