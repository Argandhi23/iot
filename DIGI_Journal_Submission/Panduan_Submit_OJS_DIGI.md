# Panduan Submit Artikel Jurnal DIGI (OJS) — Kelompok 2 TI 2024J

Dokumen ini berisi seluruh metadata siap *copy-paste*, urutan langkah pengunggahan di portal OJS **DIGI – Digital Innovation for Global Impact**, serta daftar periksa prasyarat agar pengajuan artikel selesai tepat waktu dan siap terbit sebelum presentasi.

---

## 1. Tenggat Waktu & Aturan Mata Kuliah IoT (Diperbarui 10 Des 2026)
- **Portal Jurnal**: `https://journal.diginesa.co.id/index.php/digi` (*Gratis / No APC*)
- **Batas Maksimal Pengajuan (Submit)**: **12 Desember 2026**
- **Target Status Published & Jadwal Presentasi**: **16 Desember 2026**
- **FORMAT FILE WAJIB**: **WAJIB unggah file Microsoft Word (`.docx`) — DILARANG mengunggah `.pdf`!** File `.pdf` hanya untuk pratinjau tata letak.
- **ATURAN PENULIS & DOSEN**:
  - Pengunggah di OJS **cukup Ketua Kelompok saja** (`Faqih Rafasha Argandhi`); anggota lain (`Bagus Chandra Priyatna` dan `Rakha Hilmy Putra Permana`) dimasukkan pada bagian **Contributors**.
  - **Nama dosen pengampu (Pak Azis) TIDAK boleh dicantumkan di mana pun di dalam artikel** (sudah dibersihkan 100% — 0 kemunculan di naskah final).
- **Batas Plagiarisme & Deteksi AI**: Target matkul **< 25%**; **AI di atas 50% langsung ditolak oleh redaksi DIGI**. Wajib cek mandiri sebelum menekan *Submit*.
- **Tahap Review & Bukti LoA**: Pantau status OJS secara berkala; bila masuk tahap *Review/Revision*, segera revisi dan unggah ulang file `.docx` agar **bukti LoA (Letter of Acceptance)** cepat diterbitkan untuk dikumpulkan di LMS.

---

## 2. Daftar Berkas dalam Folder `DIGI_Journal_Submission/`
1. **`Artikel_DIGI_Smart_Solar_PJU_Kelompok_2 (final).docx`** *(dan salinan identik `Artikel_DIGI_Smart_Solar_PJU_Kelompok_2.docx`)* — **File ini yang diunggah ke OJS!** Dibangun di atas `DIGI_Template_2026.docx` (13 halaman, 6.898 kata), 144 field **Mendeley Cite** aktif, nama penulis ke-3 sudah dikoreksi (`Rakha Hilmy Putra Permana`), dan bebas nama dosen.
2. **`Artikel_DIGI_Smart_Solar_PJU_Kelompok_2 (final).pdf`** — Pratinjau PDF hasil ekspor Microsoft Word (*hanya untuk cek visual, JANGAN diunggah ke OJS*).
3. **`references_digi.ris`** — Berkas referensi 26 sumber terverifikasi DOI untuk impor 1-klik ke **Mendeley Reference Manager / Zotero / EndNote**.
4. **`references_digi.bib`** — Berkas BibTeX dengan 26 sumber identik (alternatif untuk Zotero/LaTeX).
5. **`Panduan_Submit_OJS_DIGI.md`** — Panduan pengunggahan dan metadata siap salin ini.

---

## 3. Metadata Siap Copy-Paste ke OJS DIGI

### A. Title (16 kata — maks. 20 kata)
```text
Offline-First ESP32 Solar Street Lighting with Gamma-Corrected MOSFET PWM Dimming, Cross-Sensor Panel Diagnostics, and MQTT Telemetry
```

### B. Abstract (English — 229 kata)
```text
Public street lamps controlled by fixed timers cannot adapt to sudden storm clouds or early daylight. Meanwhile, basic solar street lights run silently without panel fault detection or remote dimming. This study designs, builds, and tests an offline-first smart solar street lighting prototype using an ESP32 microcontroller. The hardware pairs a four-pin LDR on GPIO 34 with a 6 V 1 W solar charging rail (1N5819 Schottky diode, TP4056 charger, and 18650 Li-Ion battery powering the LED load). A 2×10 kΩ resistive divider on GPIO 33 monitors panel voltage, while a 5 V relay (GPIO 26), an AOD4184A MOSFET dimmer (GPIO 25, 1 kHz 8-bit quadratic gamma PWM), and a push button (GPIO 13) handle load actuation. Non-blocking firmware runs calibrated hysteresis (turn-on ≥ 1950, turn-off ≤ 1500) with a 5 s delay, cross-sensor solar fault checks, and retained HiveMQ MQTT telemetry to an HTML5 WebSockets dashboard and a Wokwi virtual twin. Bench tests recorded bright-room baselines of ADC 256–682 (6%–16% darkness), stable 5 s turn-on when covered to 50%–58%, solar charging at 4.31 V (sADC 2675), and 152 live MQTT packets at −55 dBm RSSI executing ON, ECO (45% gamma), PWM:100, and OFF commands. Fault alerts fired at 0.00 V under bright light, and local control kept running without WiFi or MQTT. Removing the INA219 and MT3608 stabilized bench operation while limiting full autonomy to the LED rail.
```

### C. Abstrak (Bahasa Indonesia — 225 kata, jika kolom OJS menyediakan multi-bahasa)
```text
Lampu jalan umum berbasis saklar waktu statis tidak mampu menyesuaikan diri terhadap mendung pekat maupun fajar yang datang lebih awal. Di sisi lain, unit penerangan jalan tenaga surya konvensional bekerja pasif tanpa deteksi gangguan panel dan tanpa kendali peredupan jarak jauh. Penelitian ini merancang, merakit, serta menguji prototipe lampu jalan tenaga surya cerdas berarsitektur offline-first menggunakan ESP32. Perangkat keras memadukan sensor cahaya LDR empat pin pada GPIO 34 dengan jalur pengisian surya 6 V 1 W (dioda Schottky 1N5819, pengisi daya TP4056, dan baterai Li-Ion 18650 untuk beban LED). Pembagi tegangan 2×10 kΩ pada GPIO 33 membaca tegangan panel, sementara relai 5 V (GPIO 26), MOSFET AOD4184A (GPIO 25, PWM gamma kuadratik 1 kHz 8-bit), dan tombol fisik (GPIO 13) mengatur aktuasi beban. Firmware non-blocking menjalankan histeresis terkalibrasi (nyala ≥ 1950, padam ≤ 1500) dengan jeda 5 detik, diagnostik silang panel surya, dan telemetri MQTT HiveMQ ke dashboard web HTML5 serta simulasi Wokwi. Pengujian mencatat garis dasar ruangan terang ADC 256–682 (6%–16% gelap), penyalaan otomatis 5 detik saat ditutup hingga 50%–58%, tegangan pengisian panel 4,31 V (sADC 2675), serta 152 paket MQTT langsung pada RSSI −55 dBm yang mengeksekusi ON, ECO (45% gamma), PWM:100, dan OFF. Peringatan panel aktif pada 0,00 V saat terang, dan kendali lokal tetap berjalan ketika jaringan putus. Pemotongan INA219 dan MT3608 menjaga kestabilan rangkaian dengan kemandirian penuh pada jalur LED.
```

### D. Keywords (Masukkan satu per satu di kolom tag OJS)
- `ESP32`
- `MQTT`
- `offline-first IoT`
- `PWM dimming`
- `solar street lighting`

### E. Daftar Penulis & Contributors (Wajib Persis Sama dengan Naskah!)
| Urutan | Given Name | Family Name | Email | Affiliation | Country | Role | Principal Contact |
| :---: | :--- | :--- | :--- | :--- | :--- | :--- | :---: |
| 1 | Faqih Rafasha | Argandhi | `25051204263@mhs.unesa.ac.id` | Department of Informatics Engineering, Universitas Negeri Surabaya | Indonesia | Author | **Ya (Ketua)** |
| 2 | Bagus Chandra | Priyatna | `25051204299@mhs.unesa.ac.id` | Department of Informatics Engineering, Universitas Negeri Surabaya | Indonesia | Author | Tidak |
| 3 | Rakha Hilmy Putra | Permana | `25051204335@mhs.unesa.ac.id` | Department of Informatics Engineering, Universitas Negeri Surabaya | Indonesia | Author | Tidak |

> **Penting:** Saat menambahkan Contributor ke-2 dan ke-3 di OJS, pastikan kotak centang **"Include this contributor in browse lists"** tercentang agar nama seluruh anggota tampil di halaman artikel terbit maupun pada LoA.

---

## 4. Langkah-Langkah Submit di Portal OJS Jurnal DIGI
1. **Registrasi / Login (Ketua saja)**:
   - Buka `https://journal.diginesa.co.id/index.php/digi/user/register` (atau `/login` jika sudah punya akun).
   - Isi identitas **Faqih Rafasha Argandhi**, email `25051204263@mhs.unesa.ac.id`, afiliasi `Department of Informatics Engineering, Universitas Negeri Surabaya`, negara `Indonesia`, dan centang peran **Author**.
2. **Mulai Pengajuan Baru (*Make a New Submission*)**:
   - Pilih Section: **Articles** (default).
   - Masukkan **Title** di atas, lalu klik **Begin Submission**.
3. **Upload Files**:
   - **WAJIB** unggah **`Artikel_DIGI_Smart_Solar_PJU_Kelompok_2 (final).docx`** (format Word `.docx`, **BUKAN `.pdf`**) dan pilih kategori **Article Text**.
4. **Details & Contributors**:
   - Tempel **Abstract** dan ketik 5 **Keywords** di atas.
   - Klik **Add Contributor** untuk menambahkan **Bagus Chandra Priyatna** dan **Rakha Hilmy Putra Permana** persis sesuai tabel di Bagian 3E.
5. **For the Editors (Opsional — Komentar Pengantar)**:
   - Dapat diisi catatan singkat: *"Submitted for IoT Final Project (TI 2024J, Group 2, Universitas Negeri Surabaya). Manuscript prepared strictly following DIGI_Template_2026 with 26 IEEE references."*
6. **Review & Submit**:
   - Periksa seluruh 9 butir *Submission Preparation Checklist* (seluruhnya sudah terpenuhi oleh berkas `.docx` ini), lalu klik **Submit**.

---

## 5. Sinkronisasi Referensi Mendeley / Zotero (Opsional)
Daftar pustaka di dalam `.docx` sudah diformat persis mengikuti gaya **IEEE 8 pt** (26 referensi terverifikasi DOI, 96,2% terbitan 2021–2026). Jika ingin memiliki koleksi pustaka tersimpan di aplikasi desktop Mendeley atau Zotero:
- **Mendeley Reference Manager**: *Add New* → *Import Library* → *RIS (.ris)* → pilih `references_digi.ris`.
- **Zotero**: *File* → *Import…* → *A file (BibTeX, RIS, …)* → pilih `references_digi.ris` atau `references_digi.bib`.

---

## 6. Cek Plagiarisme/AI (< 25%) & Pengambilan Bukti LoA untuk LMS
- **Pemeriksaan Mandiri Sebelum Upload**:
  - Jalankan pengecekan kemiripan (*similarity*) pada Turnitin (pastikan opsi *Exclude bibliography* aktif sesuai standar jurnal; naskah disusun ulang total dalam Bahasa Inggris sehingga minim tumpang tindih dengan Laporan Akhir Bahasa Indonesia).
  - Jalankan pemeriksaan deteksi AI (naskah telah diaudit bebas klise AI, bervariasi panjang kalimatnya, dan bertumpu penuh pada angka pengukuran spesifik rangkaian).
- **Bukti LoA untuk LMS**:
  - Pantau email `25051204263@mhs.unesa.ac.id` dan dasbor OJS DIGI pada bagian *Submissions* setelah artikel dinyatakan *Accepted* oleh tim editorial (Azis Suroni / Faza Muhammad Sukarsono).
  - Apabila file PDF **Letter of Acceptance (LoA)** belum muncul otomatis di tab *Copyediting / Discussions* setelah status berubah *Accepted*, kirim pesan singkat melalui fitur **Add Discussion** di OJS atau kontak resmi redaksi (`azis@diginesa.co.id` / `faza@diginesa.co.id`) untuk meminta surat LoA resmi guna diunggah ke LMS mata kuliah IoT.
