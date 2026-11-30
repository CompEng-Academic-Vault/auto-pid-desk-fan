# Pemetaan Pin & Jalur Kelistrikan (`pinout.md`)

Dokumen ini menjadi acuan standar sambungan kabel antara **Arduino Uno R3**, **Sensor Suhu DHT22**, **Modul MOSFET IRF520**, **Kipas DC 12V**, dan **Adaptor 12V 2A**.

> **Catatan Konsistensi:** Nomor pin pada tabel di bawah ini sudah disamakan dengan seluruh kode di folder `firmware/` (`DHTPIN = 2` dan `FAN_PWM_PIN = 9`). Jika saat perakitan fisik ada pin yang dipindah, wajib perbarui file ini beserta kode `.ino` terkait.

---

## 1. Tabel Koneksi Pin ke Arduino Uno R3

| Modul / Komponen | Pin di Modul / Komponen | Pin di Arduino Uno R3 | Fungsi & Keterangan |
| :--- | :--- | :--- | :--- |
| **Sensor Suhu DHT22** | `VCC` / `+` | `5V` | Suplai daya 5V untuk sensor |
| **Sensor Suhu DHT22** | `DATA` / `OUT` / `S` | `D2` | Jalur data suhu digital (`#define DHTPIN 2`) |
| **Sensor Suhu DHT22** | `GND` / `-` | `GND` | *Ground* sensor |
| **Modul MOSFET IRF520** | `SIG` / `PWM` | `D9` | Sinyal kontrol kecepatan PWM (`FAN_PWM_PIN = 9`) |
| **Modul MOSFET IRF520** | `VCC` | `5V` *(cek label PCB modul)* | Referensi tegangan logika modul |
| **Modul MOSFET IRF520** | `GND` | `GND` | **Wajib terhubung ke `GND` Arduino & `-` Adaptor 12V** |

---

## 2. Jalur Daya Khusus Kipas 12V (Terpisah dari Pin 5V Arduino)

| Sumber / Modul | Terminal / Kabel | Terhubung Ke | Keterangan |
| :--- | :--- | :--- | :--- |
| **Jack DC Female Terminal Block** | Terminal `+` | Terminal `VIN` / `+` pada MOSFET IRF520 | Jalur daya utama 12V dari adaptor (bisa disisipi saklar *On/Off*) |
| **Jack DC Female Terminal Block** | Terminal `-` | Terminal `GND` MOSFET IRF520 **dan** pin `GND` Arduino Uno | **Common Ground** (wajib disatukan agar sinyal PWM terbaca stabil) |
| **Modul MOSFET IRF520** | Terminal Output `V+` | Kabel Merah (`+`) Kipas DC 12V | Jalur positif menuju kipas |
| **Modul MOSFET IRF520** | Terminal Output `V-` | Kabel Hitam (`-`) Kipas DC 12V | Jalur negatif kipas (diatur buka-tutup oleh MOSFET via PWM) |

---

## 3. Checklist Pengecekan Sebelum Menyalakan Daya

- [ ] **Tidak mengambil daya kipas 12V dari pin `5V` Arduino** (kipas disuplai dari Adaptor 12V 2A).
- [ ] **Common Ground terpasang:** Jalur `-` Adaptor 12V, `GND` MOSFET IRF520, dan `GND` Arduino Uno sudah saling terhubung.
- [ ] **Polaritas `+` dan `-` tidak terbalik** pada *Jack DC Terminal Block*, terminal input MOSFET, dan kabel kipas.
- [ ] **Sinyal PWM terpasang di pin berlabel `~` (`D9`)**, bukan pin digital non-PWM.

