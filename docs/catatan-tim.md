# Catatan & Skenario Pengujian

Dokumen ini diisi secara bertahap mulai dari uji komponen mentah, *tuning* PID, hingga pengujian akhir setelah perapian fisik.

---

## 0. Sketsa Penempatan Fisik (Dudukan & Sensor)

```text
   Tampak Samping (Di Atas Meja)

      [ Grill Besi ]  [ Kipas 12cm ]  [ Grill Besi ]
            |               |               |
            +---------------+---------------+   ---> Arah Hembusan Angin
                    |               |                (ke area meja / area uji)
             [ 2x Plat Siku L ]
      =============================================
      [      Tutup Box Proyek Elektronik          ]   [ Sensor DHT22 ]
      [  (Arduino Uno, Breadboard 400 titik,      ]    (Jarak ~15–25 cm di area
      [   MOSFET IRF520, Jack DC, Saklar On/Off)  ]     aliran udara / meja uji)
      =============================================
```
---

## Tahap 1: Uji Dasar Sensor & PWM (Minggu 1)

### 1.1 Uji Pembacaan Sensor Suhu
- **Sensor yang dipakai:** DHT22 
- **Kondisi uji:** Sensor diletakkan di suhu ruang normal (tanpa sumber panas tambahan).
- **Target/harapan:** Nilai suhu terbaca wajar dan konsisten di *Serial Monitor*.
- **Hasil pengujian:** [belum diuji / berhasil / kendala]
- **Catatan/kendala:** [tulis jika ada bacaan aneh atau kabel longgar]

### 1.2 Uji Kontrol Kecepatan Kipas (PWM)
- **Aktuator & driver:** Kipas DC 12V + MOSFET
- **Skenario:** Menguji nilai PWM rendah, menengah, dan tinggi.
- **Target/harapan:** Putaran kipas berubah halus sesuai nilai PWM tanpa *drop* daya.
- **Hasil pengujian:** [belum diuji / berhasil / kendala]
- **Catatan/kendala:** [tulis batas PWM minimum kipas mulai berputar jika ada]

---

## Tahap 2: Uji Respon & Tuning PID (Minggu 2)

- **Setpoint suhu:** [misal: 26] °C
- **Parameter awal:** Kp = [isi], Ki = [isi], Kd = [isi]
- **Alat bantu perubahan suhu:** [misal: sumber panas kecil seperti hairdryer/lampu pijar pada jarak aman, lalu dibiarkan turun]

| Percobaan | Kondisi / Gangguan Suhu | Suhu Awal (°C) | Suhu Puncak (°C) | Respon Kecepatan Kipas (PWM) | Kestabilan / Catatan |
| :--- | :--- | :---: | :---: | :---: | :--- |
| Uji 1 | Suhu ruang normal | - | - | - | [isi hasil] |
| Uji 2 | Suhu dinaikkan bertahap | - | - | - | [isi hasil] |
| Uji 3 | Diberi panas lalu didinginkan | - | - | - | [isi hasil] |

### Ringkasan Tuning (Kp, Ki, Kd)
- **Efek perubahan Kp:** [isi observasi]
- **Efek perubahan Ki:** [isi observasi]
- **Efek perubahan Kd:** [isi observasi]
- **Nilai PID terpilih:** Kp = [isi], Ki = [isi], Kd = [isi]

---

## Tahap 3: Uji Final Setelah Perapian (Minggu 3)

- **Kondisi fisik:** [dudukan/rumah kipas sudah dirapikan / kabel sudah ditata]
- **Ulangi skenario utama:** [pastikan hasil tetap konsisten setelah dipindah atau dirapikan]
- **Hasil akhir:** [siap demo / perlu perbaikan kecil]
- **Kesimpulan singkat pengujian:** [isi ringkasan untuk bahan laporan & presentasi]


