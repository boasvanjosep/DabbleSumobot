# DESIGN.md

Produk: DabbleSumobot (Sumobot ESP32 dengan kontrol GamePad Dabble)
Pengguna: Perakit robot, mahasiswa, dan penilai repo yang membuka README di desktop maupun HP
Tugas utama: (1) Memasang kabel Motor Driver ke ESP32 dan motor tanpa salah pin/catu daya, (2) Memahami arah gerak untuk tiap tombol GamePad
Tiga kata sifat: tegas, cetak-siap, lugas
Referensi (dan apa yang diambil): Lembar panduan perakitan fisik Arduino Starter Kit dan manual kit robotik Tamiya — gambar garis monoline di atas kertas putih, label besar yang tetap terbaca di layar kecil, kode bentuk/pola selain warna agar tahan cetak hitam-putih, tanpa hiasan web.

## Warna (peran: hex)
Semua pasangan teks dan grafik bermakna telah diuji dengan `cek_kontras.py` (semua lolos WCAG 2.2 AA `≥ 4,5:1` teks normal dan `≥ 3:1` SC 1.4.11 komponen UI/grafik).

- `background`: `#FFFFFF` (kertas bersih)
- `surface`: `#F2F4F3` (bidang komponen PCB ringan; `#141816` di atasnya = `16.22:1`)
- `teks`: `#141816` (tinta utama; di atas `#FFFFFF` = `17.92:1`)
- `teks-sekunder`: `#444C48` (keterangan & label teknis; di atas `#FFFFFF` = `8.85:1`, `#F2F4F3` = `8.01:1`)
- `aksen` (jalur sinyal maju & Motor A): `#0A4D8C` (biru tinta teknik; di atas `#FFFFFF` = `8.56:1`)
- `status` (mundur / baterai `+` / peringatan): `#9E2A2B` (merah bata gelap; di atas `#FFFFFF` = `7.45:1`)
- `batas / netral aktif / non-aktif`: `#59615D` (abu grafit; di atas `#FFFFFF` = `6.38:1`, `#F2F4F3` = `5.77:1`)

## Pembeda Non-Warna (WCAG SC 1.4.1)
- Pada diagram kabel: sinyal Motor A memakai garis **penuh** (`A1`, `A2`), sedangkan sinyal Motor B memakai garis **putus-putus panjang** (`B1`, `B2`).
- Pada peta kontrol: maju/mundur **penuh** memakai panah **terisi (solid)**, setengah kecepatan memakai panah **berongga (hollow)**, dan berhenti memakai **balok datar** disertai angka PWM (`+255`, `+127`, `0`, `−127`, `−255`).

## Tipografi
Font judul & teks: `Liberation Sans` (sentence case, bobot `700` untuk judul/subjudul dan `400` untuk keterangan).
Font identitas pin & angka: `DejaVu Sans Mono` (`font-variant-numeric: tabular-nums`).
Skala (kanvas lebar `1280px` agar terbaca besar di README desktop maupun HP):
- Judul utama: `34px` (`line-height: 1.15`)
- Kalimat pengantar: `17px` (`line-height: 1.45`)
- Judul kelompok / nama tombol: `16–18px`
- Label pin & nilai PWM: `14–16px`
- Keterangan teknis minimal: `13px`

## Layout
Fokus utama: Satu diagram kerja langsung per gambar (skema sambungan fisik pada `pinout_wiring_diagram.png`; peta visual tombol dan arah roda pada `gamepad_control_map.png`).
Sketsa:
- `pinout_wiring_diagram.png` (`1280×740`):
  - Judul + 1 kalimat pengantar rata kiri (tanpa garis header web / metadata pojok).
  - Diagram lebar penuh: `[ESP32]` — jalur kabel `[A1, A2, B1, B2, GND]` — `[Dual H-Bridge + leader line L298N]` — `[Motor A & B]`, dengan `[Baterai]` langsung di bawah driver.
  - Tidak ada footer chrome atau 4 kolom teks web.
- `gamepad_control_map.png` (`1280×840`):
  - Judul + 1 kalimat pengantar rata kiri.
  - Kolom kiri sempit: gambar kontroler Dabble (hanya tombol aktif yang diisi pekat) + legenda simbol panah solid/hollow/datar.
  - Area utama kanan: 3 kelompok gerakan berjeda lega — *Lurus & berhenti* (3), *Belok halus dua tombol* (4), *Pivot & putar di tempat* (4) — masing-masing menampilkan siluet robot tampak atas, panah arah roda, tombol, dan angka PWM kiri/kanan.
Elemen pembeda: Pengkodean ganda bentuk + pola garis (solid vs putus-putus, panah solid vs berongga) sehingga tetap terbaca bila dicetak hitam-putih.

## Hindari
- Latar gelap, dot-grid, gradien pelangi, glow, dan bayangan drop-shadow.
- Kartu bersarang atau bingkai kotak luar tipis mengelilingi seluruh kanvas.
- Pola judul `Kata — NamaProyek`, eyebrow `ALL CAPS`, titik `●` dekoratif, atau footer URL ala halaman web.
- Membedakan status atau arah hanya lewat perubahan warna gelap/terang.
- Pin/lubang dekoratif pada ESP32 yang tidak dipakai oleh rangkaian.
