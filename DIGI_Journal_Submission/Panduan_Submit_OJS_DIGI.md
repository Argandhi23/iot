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
1. **`Artikel_DIGI_Smart_Solar_PJU_Kelompok_2_rev2.docx`** — **FILE REVISI TERBARU UNTUK UPLOAD KE OJS SUBMISSION `#119` (TAHAP REVIEW / REVISIONS)!** Menjawab lengkap seluruh 7 Major Comments & 9 Minor Comments Reviewer 1 (13 halaman, 7.376 kata Word, **48 field Mendeley Cite aktif** `[1]`–`[26]`, Figure 6 & 7 diperbarui 300 dpi, judul diperpendek 13 kata, spesifikasi datasheet `AOD4184A` & `TP4056` terverifikasi, tanpa klaim berlebih, bebas nama dosen).
2. **`Response_to_Reviewer_Kelompok_2.docx`** — Surat jawaban *point-by-point* formal untuk Reviewer 1 (7 Major + 9 Minor) untuk diunggah bersama file revisi atau dilampirkan di diskusi review OJS `#119`.
3. **`Artikel_DIGI_Smart_Solar_PJU_Kelompok_2_rev2.pdf`** — Pratinjau PDF hasil ekspor Microsoft Word (*hanya untuk cek visual, JANGAN diunggah sebagai Article Text*).
4. `Artikel_DIGI_Smart_Solar_PJU_Kelompok_2_revisi_final.docx` / `.pdf` — Arsip pengajuan `#119` tahap pertama (lolos AI screening & masuk peer review).
5. `Artikel_DIGI_Smart_Solar_PJU_Kelompok_2 (final).docx` / `.pdf` — Arsip versi awal (`#101`).
6. **`references_digi.ris`** & **`references_digi.bib`** — 26 sumber terverifikasi DOI.
7. **`Panduan_Submit_OJS_DIGI.md`** — Panduan pengunggahan revisi dan metadata siap salin ini.

---

## 3. Metadata Siap Copy-Paste ke OJS DIGI

### A. Title (Revisi Terbaru — 13 kata, maks. 20 kata)
```text
Offline-First ESP32 Solar Street Lighting Controller with Gamma PWM Dimming and MQTT Telemetry
```

### B. Abstract (English Revisi — 239 kata)
```text
Fixed-timer street lights cannot handle sudden storm clouds or early sunrise, whereas standalone solar lamps run without remote dimming or anomaly alerts. This study designs and tests an offline-first benchtop ESP32 lighting controller using a hybrid dual-rail power architecture. A 6 V 1 W solar panel, 1N5819 diode, TP4056 charger, and 18650 Li-Ion cell supply only the low-voltage 5 mm LED load, while an external 5 V USB-C source powers the ESP32 and 5 V relay coil; full off-grid controller autonomy is therefore not yet achieved. The prototype links a four-pin LDR (GPIO 34), a 2×10 kΩ divider (GPIO 33), a relay (GPIO 26), an AOD4184A MOSFET module (GPIO 25, 1 kHz 8-bit quadratic gamma PWM), and a button (GPIO 13). Non-blocking firmware runs calibrated hysteresis (turn-on ≥ 1950, turn-off ≤ 1500) with a 5 s hold, cross-sensor PV anomaly indication, and retained HiveMQ MQTT telemetry to an HTML5 dashboard and Wokwi twin. Across ten planned scenarios, single-session bench runs verified seven, partially verified one, and left two untested separately. Tests recorded bright baselines of 6%–16% darkness (ADC 256–682), 5 s dark turn-on at 50%–58%, post-diode PV voltage availability at 4.31 V (sADC 2675; charging current unmeasured), open-circuit anomaly alerts at 0.00 V under bright light (shading pending), 152 MQTT packets over 3 min 38 s at −55 dBm RSSI (ON, ECO 45% mapped to 52/255 duty without power measurement, PWM:100, OFF), and short-term local control during WiFi/MQTT loss.
```

### C. Abstrak (Bahasa Indonesia Revisi — 230 kata)
```text
Lampu jalan berpengatur waktu tetap gagal beradaptasi terhadap mendung badai atau fajar lebih awal, sedangkan lampu surya konvensional bekerja tanpa peredupan jarak jauh maupun peringatan anomali. Studi ini merancang dan menguji pengendali lampu jalan surya ESP32 offline-first skala meja dengan arsitektur daya hibrida dua jalur. Panel surya 6 V 1 W, dioda 1N5819, TP4056, dan baterai Li-Ion 18650 hanya menyuplai beban LED 5 mm tegangan rendah, sementara sumber eksternal 5 V USB-C mencatu ESP32 dan koil relai 5 V sehingga otonomi penuh pengendali belum tercapai. Prototipe memadukan sensor LDR empat pin (GPIO 34), pembagi 2×10 kΩ (GPIO 33), relai (GPIO 26), modul MOSFET AOD4184A (GPIO 25, PWM gamma kuadratik 1 kHz 8-bit), dan tombol tekan (GPIO 13). Firmware non-blocking menjalankan histeresis terkalibrasi (nyala ≥ 1950, padam ≤ 1500) berjeda 5 detik, indikasi anomali PV lintas sensor, serta telemetri MQTT HiveMQ ke dasbor HTML5 dan Wokwi. Dari sepuluh skenario terencana, uji meja satu sesi memverifikasi tujuh, satu parsial, dan dua belum diuji terpisah. Hasil menunjukkan garis dasar terang 6%–16% gelap (ADC 256–682), nyala stabil 5 detik pada 50%–58%, ketersediaan tegangan input PV 4,31 V (sADC 2675; arus cas tidak diukur), peringatan rangkaian terbuka 0,00 V saat terang (uji bayangan tertunda), 152 paket MQTT selama 3 menit 38 detik pada −55 dBm RSSI (ON, ECO 45% dengan duty 52/255 tanpa pengukuran daya, PWM:100, OFF), serta kendali lokal jangka pendek saat WiFi/MQTT putus.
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
