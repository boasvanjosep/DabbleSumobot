# DabbleSumobot

Robot **Sumobot berbasis ESP32** yang dikendalikan lewat smartphone menggunakan aplikasi **Dabble** (modul **GamePad** via Bluetooth, nama perangkat: **`Sixa6`**).

![Diagram Pemetaan Pin Motor Driver ke ESP32](docs/images/pinout_wiring_diagram.png)

---

## Daftar Isi

1. [Alat & Bahan](#1-alat--bahan)
2. [Cara Pemasangan & Pemetaan Pin](#2-cara-pemasangan--pemetaan-pin)
3. [Cara Upload Program (Arduino IDE)](#3-cara-upload-program-arduino-ide)
4. [Cara Menggunakan (Aplikasi Dabble)](#4-cara-menggunakan-aplikasi-dabble)
5. [Pengaturan Cepat (Opsional)](#5-pengaturan-cepat-opsional)
6. [Troubleshooting Cepat](#6-troubleshooting-cepat)
7. [Struktur File & Lisensi](#7-struktur-file--lisensi)

---

## 1. Alat & Bahan

- 1x Board **ESP32** (mis. ESP32 Dev Module / WROOM-32)
- 1x **Motor Driver Dual H-Bridge** (DRV8833, MX1508, L9110S, Mini L298N, atau L298N standar)
- 2x **Motor DC** + roda (kiri & kanan) pada sasis Sumobot
- 1x **Baterai eksternal** khusus motor (sesuai tegangan motor & driver)
- Kabel jumper & kabel USB data untuk upload program
- Smartphone Android/iOS dengan aplikasi **Dabble**

---

## 2. Cara Pemasangan & Pemetaan Pin

### A. Hubungkan Pin Motor Driver ke ESP32

| Bagian Robot | Pin Motor Driver | Hubungkan ke Pin ESP32 | Fungsi |
| :--- | :--- | :---: | :--- |
| **Motor A (Roda Kiri)** | `IN1` / `A1` / `A-1A` | **`GPIO 21`** | Putar maju roda kiri |
| **Motor A (Roda Kiri)** | `IN2` / `A2` / `A-1B` | **`GPIO 22`** | Putar mundur roda kiri |
| **Motor B (Roda Kanan)** | `IN3` / `B1` / `B-1A` | **`GPIO 18`** | Putar maju roda kanan |
| **Motor B (Roda Kanan)** | `IN4` / `B2` / `B-1B` | **`GPIO 19`** | Putar mundur roda kanan |
| **Ground Bersama** | `GND` | **`GND`** | **Wajib disatukan** antara ESP32 & driver |

### B. Hubungkan Output Motor Driver ke Motor DC

| Terminal Output Driver | Sambungkan ke |
| :--- | :--- |
| `OUT1` & `OUT2` (atau `A+` & `A−`) | **Motor Kiri** (Motor A) |
| `OUT3` & `OUT4` (atau `B+` & `B−`) | **Motor Kanan** (Motor B) |

### C. Hubungkan Catu Daya (Wajib Diperhatikan)

1. Sambungkan **kutub positif (+)** baterai eksternal ke pin **`VM` / `VCC` / `12V`** motor driver.
2. Sambungkan **kutub negatif (−)** baterai eksternal ke pin **`GND`** motor driver.
3. Pastikan **`GND` ESP32** juga terhubung ke **`GND` motor driver** (*common ground*).
4. **Jangan** menyuplai daya motor DC langsung dari pin `3V3` atau `5V` ESP32 karena dapat menyebabkan ESP32 *reset* atau rusak.
5. **Khusus pengguna L298N standar:** biarkan **jumper `ENA` dan `ENB` tetap terpasang**, karena program mengendalikan arah dan kecepatan langsung lewat pin `IN1`–`IN4`.

---

## 3. Cara Upload Program (Arduino IDE)

1. **Siapkan Arduino IDE:**
   - Buka **Boards Manager**, cari dan pasang **`esp32` by Espressif Systems** (mendukung versi **2.x** maupun **3.x**).
   - Buka **Library Manager**, cari dan pasang **`DabbleESP32`**.
2. **Buka file sketch:**
   - Buka **`DABBLE_SUMOBOT/DABBLE_SUMOBOT.ino`** di Arduino IDE.
3. **Pilih board & port:**
   - Menu **Tools → Board** → pilih board ESP32 Anda (mis. `ESP32 Dev Module`).
   - Menu **Tools → Port** → pilih port COM/serial ESP32 yang terdeteksi.
4. **Upload:**
   - Klik tombol **Upload**.
   - *(Opsional)* Buka **Serial Monitor** di baud rate **`115200`** untuk memastikan muncul pesan:
     ```text
     Dabble GamePad ready. Tunggu koneksi...
     Motor Control Ready
     Initial SPEED: 255
     ```

---

## 4. Cara Menggunakan (Aplikasi Dabble)

1. Nyalakan daya ESP32 dan baterai motor.
2. Pada smartphone, aktifkan **Bluetooth** (dan izin **Lokasi / Nearby Devices** jika diminta).
3. Buka aplikasi **Dabble** → ketuk ikon koneksi Bluetooth di pojok kanan atas → pilih **`Sixa6`**.
4. Pilih modul **GamePad** (mode tombol digital).
5. Gunakan tombol di bawah ini untuk mengendalikan robot:

![Panduan Kontrol Tombol Dabble GamePad](docs/images/gamepad_control_map.png)

| Tombol di GamePad | Gerakan Robot | Roda Kiri | Roda Kanan |
| :--- | :--- | :---: | :---: |
| **`Up + Circle`** | Maju sambil belok kanan halus | Penuh maju | Setengah maju |
| **`Up + Square`** | Maju sambil belok kiri halus | Setengah maju | Penuh maju |
| **`Down + Circle`** | Mundur sambil belok kanan halus | Penuh mundur | Setengah mundur |
| **`Down + Square`** | Mundur sambil belok kiri halus | Setengah mundur | Penuh mundur |
| **`Up`** | Maju lurus | Penuh maju | Penuh maju |
| **`Down`** | Mundur lurus | Penuh mundur | Penuh mundur |
| **`Right`** | Belok kanan (pivot) | Penuh maju | Berhenti |
| **`Left`** | Belok kiri (pivot) | Berhenti | Penuh maju |
| **`Circle`** | Berputar di tempat ke kanan (*spin*) | Penuh maju | Penuh mundur |
| **`Square`** | Berputar di tempat ke kiri (*spin*) | Penuh mundur | Penuh maju |
| *(lepas semua tombol)* | Berhenti otomatis | Berhenti | Berhenti |

> Tombol `Triangle`, `Cross`, `Start`, dan `Select` tidak digunakan untuk menggerakkan motor.

---

## 5. Pengaturan Cepat (Opsional)

Jika perlu menyesuaikan sebelum upload ulang, cukup ubah baris berikut di `DABBLE_SUMOBOT/DABBLE_SUMOBOT.ino`:

- **Kecepatan robot:** ubah `const int SPEED = 255;` (rentang `0`–`255`; mis. `180` untuk pengujian awal yang lebih pelan).
- **Nama Bluetooth:** ubah `Dabble.begin("Sixa6");` ke nama lain sesuai keinginan.
- **Cek status tombol di Serial Monitor:** ubah `#define DEBUG_KEYS 0` menjadi `1`.

---

## 6. Troubleshooting Cepat

| Masalah | Penyebab Umum | Cara Mengatasi |
| :--- | :--- | :--- |
| Satu roda berputar terbalik saat tekan **Up** | Kabel motor terbalik | Tukar kedua kabel motor pada terminal `OUT1/OUT2` (kiri) atau `OUT3/OUT4` (kanan) |
| Arah belok kiri & kanan tertukar | Kabel motor kiri & kanan tertukar | Pastikan motor **kiri** masuk ke `OUT1/OUT2` (`GPIO 21/22`) dan **kanan** ke `OUT3/OUT4` (`GPIO 18/19`) |
| Motor tidak bergerak sama sekali | Belum *common GND*, baterai habis, atau jumper `ENA/ENB` terlepas | Cek sambungan `GND` ESP32 ↔ driver, cek tegangan baterai, dan pasang jumper `ENA/ENB` (untuk L298N standar) |
| ESP32 sering *restart* saat mulai jalan | Motor mengambil daya dari ESP32 | Gunakan baterai eksternal terpisah untuk pin `VM/VCC` driver motor |
| `Sixa6` tidak muncul di Dabble | Bluetooth/izin lokasi belum aktif | Nyalakan Bluetooth & Lokasi di HP, lalu tekan tombol `EN/RST` pada ESP32 |
| Error `ledcSetup` saat compile | Sketsa lama dipakai di ESP32 Core 3.x | Pastikan memakai `DABBLE_SUMOBOT/DABBLE_SUMOBOT.ino` terbaru dari repo ini |

---

## 7. Struktur File & Lisensi

```text
DabbleSumobot/
├── DABBLE_SUMOBOT/
│   └── DABBLE_SUMOBOT.ino         # Program utama ESP32 (siap buka di Arduino IDE)
├── docs/images/
│   ├── pinout_wiring_diagram.png  # Diagram pemetaan pin
│   └── gamepad_control_map.png    # Panduan tombol GamePad
├── FlowchartSumobot.fprg          # Flowchart Flowgorithm 3.0
├── .gitignore
├── LICENSE                        # MIT License
└── README.md
```

> **Catatan Flowchart:** File `FlowchartSumobot.fprg` belum menampilkan kondisi *stop* saat tombol dilepas dan menempatkan `UpPressed` di atas kombinasi `Down + Circle/Square`; perilaku aktual mengikuti program terbaru pada `DABBLE_SUMOBOT/DABBLE_SUMOBOT.ino`.

Dirilis di bawah [MIT License](LICENSE).
