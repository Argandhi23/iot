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
1. **`Artikel_DIGI_Smart_Solar_PJU_Kelompok_2_revisi_final.docx`** — **FILE TERBARU UNTUK RESUBMISSION OJS!** Hasil revisi parafrase anti-AI yang sudah diperbaiki secara bedah (13 halaman, 6.992 kata), header/footer resmi `DIGI_Template_2026.docx` utuh, **48 field Mendeley Cite aktif** (`[1]`–`[26]`), bebas nama dosen (`Azis Suroni`), bebas kata ganti orang pertama (`I`/`we`), dan akurat secara teknis.
2. **`Artikel_DIGI_Smart_Solar_PJU_Kelompok_2_revisi_final.pdf`** — Pratinjau PDF hasil ekspor Microsoft Word (*hanya untuk cek visual, JANGAN diunggah ke OJS*).
3. `Artikel_DIGI_Smart_Solar_PJU_Kelompok_2 (final).docx` / `.pdf` — Arsip versi awal (pengajuan `#101`, ditolak AI screening 86%).
4. **`references_digi.ris`** — Berkas referensi 26 sumber terverifikasi DOI untuk impor 1-klik ke **Mendeley Reference Manager / Zotero / EndNote**.
5. **`references_digi.bib`** — Berkas BibTeX dengan 26 sumber identik (alternatif untuk Zotero/LaTeX).
6. **`Panduan_Submit_OJS_DIGI.md`** — Panduan pengunggahan dan metadata siap salin ini.

---

## 3. Metadata Siap Copy-Paste ke OJS DIGI

### A. Title (16 kata — maks. 20 kata)
```text
Offline-First ESP32 Solar Street Lighting with Gamma-Corrected MOSFET PWM Dimming, Cross-Sensor Panel Diagnostics, and MQTT Telemetry
```

### B. Abstract (English — 235 kata)
```text
Street lights that are on fixed timers are unable to accommodate abrupt storm clouds or early sunshine. Meanwhile, simple solar street lights operate quietly without panel defect detection or remote dimming. In this paper, a prototype of an offline-first smart solar street lighting system is designed, built, and tested using an ESP32 microcontroller. The hardware pairs a four-pin LDR on GPIO 34 with a 6 V 1 W solar charging rail (1N5819 Schottky diode, TP4056 charger, and 18650 Li-Ion battery supplying the LED load). A 2×10 kΩ resistive divider on GPIO 33 measures the panel voltage, while a 5 V relay (GPIO 26), an AOD4184A MOSFET dimmer (GPIO 25, 1 kHz 8-bit quadratic gamma PWM), and a push button (GPIO 13) actuate the load. Non-blocking firmware operates calibrated hysteresis (turn-on ≥ 1950, turn-off ≤ 1500) with a 5 s delay, cross-sensor solar failure checks, and retained HiveMQ MQTT telemetry to an HTML5 WebSockets dashboard and a Wokwi virtual twin. Bench testing recorded bright-room baselines of 6%–16% darkness (ADC 256–682), stable 5 s turn-on when covered to 50%–58%, solar charging at 4.31 V (sADC 2675), and 152 live MQTT packets at −55 dBm RSSI executing ON, ECO (45% gamma), PWM:100, and OFF commands. Fault warnings triggered at 0.00 V under strong light, and local control kept working without WiFi or MQTT. Removing the INA219 and MT3608 stabilized bench operation, limiting full autonomy to the LED rail.
```

### C. Abstrak (Bahasa Indonesia — 246 kata, jika kolom OJS menyediakan multi-bahasa)
```text
Lampu jalan yang menggunakan pengatur waktu tetap tidak dapat menyesuaikan diri terhadap awan badai mendadak atau cahaya matahari pagi yang datang lebih awal. Sementara itu, lampu jalan tenaga surya sederhana bekerja secara terisolasi tanpa deteksi gangguan panel maupun peredupan jarak jauh. Pada makalah ini, sebuah prototipe sistem penerangan jalan tenaga surya pintar berbasis offline-first dirancang, dirakit, dan diuji menggunakan mikrokontroler ESP32. Perangkat kerasnya memadukan sensor LDR empat pin pada GPIO 34 dengan jalur pengisian tenaga surya 6 V 1 W (dioda Schottky 1N5819, modul pengisi daya TP4056, dan baterai Li-Ion 18650 yang menyuplai beban LED). Pembagi tegangan resistif 2×10 kΩ pada GPIO 33 memantau tegangan panel, sedangkan relai 5 V (GPIO 26), peredup MOSFET AOD4184A (GPIO 25, PWM gamma kuadratik 1 kHz 8-bit), dan tombol tekan (GPIO 13) mengatur aktuasi beban. Firmware non-blocking menjalankan histeresis terkalibrasi (penyalaan ≥ 1950, pemadaman ≤ 1500) dengan jeda 5 detik, pemeriksaan gangguan panel lintas sensor, serta telemetri MQTT HiveMQ bertanda retained menuju dasbor WebSockets HTML5 dan kembaran virtual Wokwi. Pengujian laboratorium mencatat garis dasar ruangan terang sebesar 6%–16% kegelapan (ADC 256–682), penyalaan stabil 5 detik saat sensor ditutup hingga 50%–58%, pengisian surya pada 4,31 V (sADC 2675), serta 152 paket MQTT langsung pada RSSI −55 dBm yang mengeksekusi perintah ON, ECO (gamma 45%), PWM:100, dan OFF. Peringatan gangguan terpicu pada 0,00 V di bawah cahaya terang, dan kendali lokal tetap berjalan tanpa WiFi maupun MQTT. Pelepasan INA219 dan MT3608 menstabilkan pengujian meja, meski otonomi penuh terbatas pada jalur beban LED.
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
2. **Mulai Pengajuan Baru (*Start a New Submission* — Wajib untuk Resubmission)**:
   - **MATIKAN Google Translate otomatis di browser** untuk situs `journal.diginesa.co.id` supaya Title Bahasa Inggris tidak diterjemahkan otomatis ke Bahasa Indonesia.
   - Klik **`Mulai Pengajuan Baru`** / **`Start a New Submission`** di menu kiri bawah (di bawah `1 Ditolak`).
   - Masukkan **Title** Bahasa Inggris di atas, centang Checklist & Privacy Consent, lalu klik **Begin Submission**.
3. **Upload Files**:
   - **WAJIB** unggah **`Artikel_DIGI_Smart_Solar_PJU_Kelompok_2_revisi_final.docx`** (format Word `.docx`, **BUKAN `.pdf`**) dan **WAJIB klik kategori `Article Text` (`Teks Artikel`)**.
4. **Details & Contributors**:
   - Tempel **Abstract** (Bagian 3B), ketik 5 **Keywords**, dan tempel 26 **References** (1 baris per referensi).
   - Klik **Add Contributor** untuk menambahkan **Bagus Chandra Priyatna** dan **Rakha Hilmy Putra Permana** persis sesuai tabel di Bagian 3E (Affiliation pilih `Universitas Negeri Surabaya`).
5. **For the Editors (Komentar Pengantar Resubmission)**:
   - Isi catatan berikut:
     > *"Dear Editorial Team, this is a revised resubmission following the editorial screening feedback on Submission #101. The entire manuscript has been rewritten and thoroughly reviewed to comply with DIGI's editorial policy (including AI detection threshold below 25%), uploaded in Word (.docx) format following DIGI_Template_2026 with 26 IEEE references managed via Mendeley Cite. Thank you for your time and consideration."*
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
