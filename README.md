# DabbleSumobot — Sumobot ESP32 dengan Kontrol GamePad Dabble

Proyek robot **Sumobot berbasis ESP32** yang dikendalikan secara nirkabel melalui smartphone menggunakan aplikasi **Dabble** (modul **GamePad** via Bluetooth, nama perangkat: **`Sixa6`**). Repositori ini mencakup kode program Arduino (`.ino`), flowchart **Flowgorithm** (`.fprg`), diagram pemetaan pin, dan matriks kontrol motor.

![Diagram Pemetaan Pin Motor Driver ke ESP32 dan Kode Program](docs/images/pinout_wiring_diagram.png)

---

## Daftar Isi

1. [Pemetaan Pin Lengkap (Motor Driver ↔ ESP32 ↔ Kode)](#1-pemetaan-pin-lengkap-motor-driver--esp32--kode)
2. [Cara Kerja PWM & Tabel Kebenaran H-Bridge](#2-cara-kerja-pwm--tabel-kebenaran-h-bridge)
3. [Matriks Kontrol GamePad Dabble](#3-matriks-kontrol-gamepad-dabble)
4. [Penjelasan Kode Program (`DABBLE_SUMOBOT.ino`)](#4-penjelasan-kode-program-dabble_sumobotino)
5. [Struktur Repositori & Catatan Flowchart](#5-struktur-repositori--catatan-flowchart)
6. [Cara Instalasi, Upload & Koneksi Dabble](#6-cara-instalasi-upload--koneksi-dabble)
7. [Troubleshooting Cepat](#7-troubleshooting-cepat)
8. [Lisensi](#8-lisensi)

---

## 1. Pemetaan Pin Lengkap (Motor Driver ↔ ESP32 ↔ Kode)

Program menggunakan **4 pin PWM langsung ke driver motor Dual H-Bridge** (tanpa mengatur pin `ENA`/`ENB` dari kode). Artinya, setiap motor dikendalikan oleh **sepasang pin input (`IN1/IN2` atau `IN3/IN4`)** untuk menentukan arah putar **sekaligus** kecepatan.

### Tabel Pemetaan Pin

| Sisi / Roda | Pin Motor Driver | Pin Fisik ESP32 | Variabel di Kode | Channel LEDC PWM | Parameter PWM | Fungsi di Program |
| :--- | :--- | :---: | :--- | :---: | :---: | :--- |
| **Motor A (Roda Kiri)** | `IN1` / `A1` / `A-1A` | **`GPIO 21`** | `inA1 = 21` | `pwmChannelA1 = 0` | `5 kHz`, `8-bit` | Sinyal PWM **Maju** roda kiri (`speed > 0`) |
| **Motor A (Roda Kiri)** | `IN2` / `A2` / `A-1B` | **`GPIO 22`** | `inA2 = 22` | `pwmChannelA2 = 1` | `5 kHz`, `8-bit` | Sinyal PWM **Mundur** roda kiri (`speed < 0`) |
| **Motor B (Roda Kanan)** | `IN3` / `B1` / `B-1A` | **`GPIO 18`** | `inB1 = 18` | `pwmChannelB1 = 2` | `5 kHz`, `8-bit` | Sinyal PWM **Maju** roda kanan (`speed > 0`) |
| **Motor B (Roda Kanan)** | `IN4` / `B2` / `B-1B` | **`GPIO 19`** | `inB2 = 19` | `pwmChannelB2 = 3` | `5 kHz`, `8-bit` | Sinyal PWM **Mundur** roda kanan (`speed < 0`) |
| **Referensi Ground** | `GND` | **`GND`** | *(non-kode)* | — | — | **Wajib Common Ground** antara ESP32 & driver |
| **Catu Daya Motor** | `VM` / `VCC` / `12V` | *(jangan ke pin 3.3V)* | *(non-kode)* | — | — | Sumber baterai eksternal khusus motor DC |

### Pemetaan Output Motor Driver ke Roda Fisik

| Output Driver Motor | Kabel ke Motor | Fungsi di Kode |
| :--- | :--- | :--- |
| `OUT1` & `OUT2` (atau `A+` & `A−`) | **Motor A — Roda Kiri** | Dikendalikan oleh `setMotorA(speed)` |
| `OUT3` & `OUT4` (atau `B+` & `B−`) | **Motor B — Roda Kanan** | Dikendalikan oleh `setMotorB(speed)` |

### Catatan Berdasarkan Jenis Motor Driver

- **DRV8833 / MX1508 / L9110S / Mini L298N (4-pin tanpa `EN`):** Hubungkan langsung `GPIO 21, 22, 18, 19` ke keempat pin input driver sesuai tabel di atas.
- **L298N Standar (memiliki pin `ENA` dan `ENB`):** Karena kode tidak mengatur pin enable, **biarkan jumper `ENA` dan `ENB` tetap terpasang** (terhubung ke `5V`/`HIGH`). Jika jumper dilepas, motor tidak akan berputar.
- **Common Ground:** Selalu satukan **`GND` ESP32** dengan **`GND` motor driver** dan **kutub negatif baterai motor** agar sinyal PWM dari ESP32 terbaca dengan benar.
- **Catu Daya Terpisah:** Jangan mengambil daya motor DC dari pin `3V3` atau `5V` ESP32 karena arus lonjakan motor dapat membuat ESP32 *reset* (*brownout*) atau merusak regulatornya.

---

## 2. Cara Kerja PWM & Tabel Kebenaran H-Bridge

Alih-alih memisahkan pin arah (`DIR`) dan pin kecepatan (`PWM`), sketsa ini memasang **1 channel LEDC PWM untuk setiap pin input H-bridge**:

| Kondisi `speed` | Nilai `IN1` (`inA1` / `inB1`) | Nilai `IN2` (`inA2` / `inB2`) | Hasil Putaran Motor | Contoh Pemanggilan |
| :--- | :---: | :---: | :---: | :--- |
| **`speed > 0`** (`1 .. 255`) | `PWM = speed` | `0` (`LOW`) | **Maju** | `setMotorA(255)` / `setMotorB(127)` |
| **`speed < 0`** (`-255 .. -1`) | `0` (`LOW`) | `PWM = -speed` | **Mundur** | `setMotorA(-255)` / `setMotorB(-127)` |
| **`speed == 0`** | `0` (`LOW`) | `0` (`LOW`) | **Stop / Coast** | `stopAll()`, pivot satu roda |

- **Frekuensi PWM `pwmFreq = 5000` (5 kHz):** Dipilih agar suara dengungan motor lebih nyaman sekaligus menjaga *switching loss* driver tetap rendah.
- **Resolusi PWM `pwmResolution = 8` (8-bit):** Rentang *duty cycle* adalah `0` (0% / mati) hingga `255` (100% / penuh).
- **Pembagian kecepatan belok halus:** `SPEED / 2` pada tipe `int` menghasilkan `255 / 2 = 127` (~50% *duty cycle*), dan `-SPEED / 2 = -127`.

---

## 3. Matriks Kontrol GamePad Dabble

![Matriks Prioritas Tombol Dabble GamePad dan Kecepatan Motor](docs/images/gamepad_control_map.png)

Di dalam `loop()`, kombinasi **2 tombol diperiksa lebih dulu** sebelum kondisi **1 tombol**. Hal ini mencegah aksi belok halus (`Up + Circle` misalnya) tertimpa oleh perintah maju lurus (`Up`).

| Prioritas | Kondisi Tombol | Aksi Robot | `setMotorA` (Kiri) | `setMotorB` (Kanan) | Output `Serial` |
| :---: | :--- | :--- | :---: | :---: | :--- |
| 1 | `Up + Circle` | Maju + belok kanan halus | `+255` | `+127` | `Forward-Right (gentle) [Up + Circle]` |
| 2 | `Up + Square` | Maju + belok kiri halus | `+127` | `+255` | `Forward-Left (gentle) [Up + Square]` |
| 3 | `Down + Circle` | Mundur + belok kanan halus | `-255` | `-127` | `Backward-Right (gentle) [Down + Circle]` |
| 4 | `Down + Square` | Mundur + belok kiri halus | `-127` | `-255` | `Backward-Left (gentle) [Down + Square]` |
| 5 | `Up` | Maju lurus penuh | `+255` | `+255` | `Forward` |
| 6 | `Down` | Mundur lurus penuh | `-255` | `-255` | `Backward` |
| 7 | `Right` | Pivot kanan (kanan diam) | `+255` | `0` | `Turn Right (pivot): left full, right stop` |
| 8 | `Left` | Pivot kiri (kiri diam) | `0` | `+255` | `Turn Left (pivot): right full, left stop` |
| 9 | `Circle` | Spin kanan di tempat | `+255` | `-255` | `Spin Right (Circle)` |
| 10 | `Square` | Spin kiri di tempat | `-255` | `+255` | `Spin Left (Square)` |
| 11 | *(tidak ada)* | Berhenti otomatis | `0` | `0` | *(tidak mencetak)* |

> **Catatan:** Tombol `Triangle`, `Cross`, `Start`, dan `Select` tidak menggerakkan motor, namun statusnya tetap dapat ditampilkan di Serial Monitor dengan mengaktifkan `#define DEBUG_KEYS 1`.

---

## 4. Penjelasan Kode Program (`DABBLE_SUMOBOT.ino`)

### A. Inklusi Library & Konfigurasi Dabble
```cpp
#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE
#include <DabbleESP32.h>
```
`CUSTOM_SETTINGS` + `INCLUDE_GAMEPAD_MODULE` membatasi library Dabble agar hanya mengompilasi modul **GamePad**, sehingga ukuran firmware dan pemakaian memori ESP32 lebih hemat.

### B. Opsi Debug Tombol (`DEBUG_KEYS`)
```cpp
#define DEBUG_KEYS 0
```
- Nilai `0` *(default)*: fungsi `printKeyState()` tidak dipanggil agar Serial Monitor tetap bersih.
- Nilai `1`: setiap siklus `loop()` akan mencetak daftar tombol Dabble yang sedang ditekan (termasuk `Triangle`, `Cross`, `Start`, dan `Select`).

### C. Deklarasi Pin, Channel PWM & Kecepatan
```cpp
const int inA1 = 21;  // Motor A (Kiri)  - IN1 -> Channel 0
const int inA2 = 22;  // Motor A (Kiri)  - IN2 -> Channel 1
const int inB1 = 18;  // Motor B (Kanan) - IN3 -> Channel 2
const int inB2 = 19;  // Motor B (Kanan) - IN4 -> Channel 3

const int pwmChannelA1 = 0;
const int pwmChannelA2 = 1;
const int pwmChannelB1 = 2;
const int pwmChannelB2 = 3;
const int pwmFreq = 5000;
const int pwmResolution = 8;
const int SPEED = 255;
```
Jika robot dirasa terlalu cepat saat pengujian awal, cukup turunkan `SPEED` (misalnya ke `180` atau `200`) tanpa perlu mengubah logika gerakan lainnya.

### D. Kompatibilitas `arduino-esp32` Core 2.x dan 3.x
Pada versi **Core 3.x**, Espressif mengganti API `ledcSetup()` + `ledcAttachPin()` menjadi `ledcAttach(pin, freq, res)` dan `ledcWrite(pin, duty)`. Sketsa ini sudah dilengkapi *helper* otomatis:
- **`pwmAttach(pin, channel)`:** memilih `ledcAttach(pin, pwmFreq, pwmResolution)` pada Core 3.x, atau `ledcSetup` + `ledcAttachPin` pada Core 2.x.
- **`pwmWrite(pin, channel, duty)`:** menulis nilai duty `0..255` ke `pin` (Core 3.x) atau `channel` (Core 2.x).

Sehingga kode dapat dikompilasi di **kedua versi board package ESP32** tanpa error dan tanpa mengubah pemetaan pin.

### E. Fungsi Penggerak Motor & Pengaman Nilai
- **`clampSpeed(int s)`:** membatasi input kecepatan ke rentang aman `-255 .. 255` agar tidak melampaui resolusi PWM 8-bit.
- **`setMotorA(int speed)` / `setMotorB(int speed)`:** menerjemahkan tanda (`+`, `-`, `0`) ke pasangan sinyal PWM `IN1/IN2` (lihat tabel kebenaran di Bagian 2).
- **`stopAll()`:** memanggil `setMotorA(0)` dan `setMotorB(0)` — juga dipanggil di akhir `setup()` untuk mencegah motor bergerak tiba-tiba saat booting.
- **`spinRight(int speed)`:** memutar roda kiri maju (`+speed`) dan roda kanan mundur (`-speed`) agar robot berputar di tempat searah jarum jam.
- **`spinLeft(int speed)`:** memutar roda kiri mundur (`-speed`) dan roda kanan maju (`+speed`) agar robot berputar di tempat berlawanan arah jarum jam.

### F. Alur `setup()` dan `loop()`
1. **`setup()`:**
   - Membuka komunikasi Serial di `115200` baud (tunggu `200 ms`).
   - Memulai Bluetooth Dabble dengan nama perangkat **`"Sixa6"`**.
   - Mengatur `GPIO 21, 22, 18, 19` sebagai `OUTPUT` dan mengaitkannya ke PWM LEDC melalui `pwmAttach()`.
   - Memanggil `stopAll()` sebagai pengaman awal, lalu mencetak versi LEDC API yang aktif ke Serial Monitor.
2. **`loop()`:**
   - Memanggil `Dabble.processInput()` untuk menyegarkan paket tombol dari smartphone.
   - Mengevaluasi prioritas tombol (`if / else if / else`) sesuai matriks di Bagian 3.
   - Menunggu `delay(50)` (`~20 Hz` polling). Jika ingin respons lebih cepat, nilai ini dapat dikurangi (mis. `20 ms`).

---

## 5. Struktur Repositori & Catatan Flowchart

```text
DabbleSumobot/
├── DABBLE_SUMOBOT/
│   └── DABBLE_SUMOBOT.ino         # Sketch utama Arduino (sesuai aturan folder Arduino IDE)
├── docs/
│   └── images/
│       ├── pinout_wiring_diagram.png
│       └── gamepad_control_map.png
├── FlowchartSumobot.fprg          # Flowchart asli (Flowgorithm 3.0)
├── .gitignore
├── LICENSE                        # MIT License
└── README.md
```

**Catatan perbedaan kecil pada `FlowchartSumobot.fprg` dibanding `.ino`:**
- Di `FlowchartSumobot.fprg`, cabang terakhir `SquarePressed` belum menambahkan blok `else` untuk `SetMotorA = 0, SetMotorB = 0` (`stopAll()`), sedangkan kode `.ino` sudah menghentikan motor otomatis ketika tidak ada tombol ditekan.
- Urutan kondisi `UpPressed` di flowchart diletakkan sebelum `Down && CirclePressed` / `Down && SquarePressed`. Di kode `.ino`, semua kombinasi 2 tombol (`Up/Down + Circle/Square`) sudah diprioritaskan paling atas agar lebih aman dan konsisten.

---

## 6. Cara Instalasi, Upload & Koneksi Dabble

1. **Prasyarat di Arduino IDE:**
   - Pasang board package **esp32 by Espressif Systems** (mendukung versi **2.x** maupun **3.x**).
   - Pasang library **DabbleESP32** melalui *Library Manager* (`Sketch → Include Library → Manage Libraries…`).
2. **Buka Sketch:**
   - Buka berkas **`DABBLE_SUMOBOT/DABBLE_SUMOBOT.ino`** di Arduino IDE. *(Sudah berada di dalam folder bernama sama sehingga tidak memicu dialog pemindahan file otomatis.)*
3. **Upload ke ESP32:**
   - Pilih board ESP32 yang digunakan (mis. `ESP32 Dev Module`) dan port serial yang sesuai.
   - Klik **Upload**.
4. **Cek Serial Monitor (opsional):**
   - Buka *Serial Monitor* pada baud rate **`115200`**. Pesan normal saat siap:
     ```text
     Dabble GamePad ready. Tunggu koneksi...
     Motor Control Ready
     Initial SPEED: 255
     ```
5. **Koneksi dari Aplikasi Dabble:**
   - Aktifkan Bluetooth & lokasi di smartphone.
   - Buka aplikasi **Dabble** → ketuk ikon konek (Bluetooth) → pilih **`Sixa6`**.
   - Masuk ke modul **GamePad** dan gunakan mode tombol digital (panah D-pad + `Circle` / `Square`).

---

## 7. Troubleshooting Cepat

| Gejala | Kemungkinan Penyebab | Solusi |
| :--- | :--- | :--- |
| Salah satu roda berputar terbalik saat tekan **Up** | Polaritas kabel motor DC tertukar | Tukar posisi kedua kabel motor pada terminal `OUT1/OUT2` (kiri) atau `OUT3/OUT4` (kanan), **atau** tukar nilai pin `inA1`/`inA2` (atau `inB1`/`inB2`) di kode |
| Motor kiri & kanan tertukar saat belok | Kabel motor A dan motor B terpasang terbalik | Pastikan motor **kiri** masuk ke `OUT1/OUT2` (`GPIO 21/22`) dan motor **kanan** ke `OUT3/OUT4` (`GPIO 18/19`) |
| Serial Monitor mencetak `Forward`, tetapi motor diam | Tidak ada *common GND*, baterai kosong, atau jumper `ENA/ENB` dilepas | Pastikan `GND` ESP32 terhubung ke `GND` driver, cek tegangan baterai motor, dan pasang jumper `ENA/ENB` jika memakai L298N standar |
| ESP32 sering *reset* saat motor mulai jalan | Suplai daya motor diambil dari ESP32 (*voltage drop*) | Pisahkan sumber daya motor ke baterai eksternal di pin `VM/VCC` motor driver |
| Error `'ledcSetup' was not declared in this scope` | Masih memakai versi lama sketsa di **arduino-esp32 Core 3.x** | Gunakan versi terbaru `DABBLE_SUMOBOT/DABBLE_SUMOBOT.ino` di repo ini yang sudah mendukung Core 2.x & 3.x otomatis |
| Perangkat `Sixa6` tidak muncul di Dabble | Bluetooth smartphone belum *pairing* atau GPS/izin perangkat sekitar nonaktif | Aktifkan Bluetooth & izin Lokasi/Nearby Devices, pastikan ESP32 mendapat daya stabil, lalu tekan tombol `EN/RST` pada ESP32 |

---

## 8. Lisensi

Proyek ini dirilis di bawah [MIT License](LICENSE).
