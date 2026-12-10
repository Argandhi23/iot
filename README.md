# Smart Solar PJU IoT — Kelompok 2 (TI 2024J, Universitas Negeri Surabaya)

Prototipe sistem **Smart Solar Penerangan Jalan Umum (PJU)** berbasis **ESP32** dengan arsitektur **Offline-First**, peredupan **PWM MOSFET D4184 berkoreksi gamma kuadratik**, diagnostik lintas-sensor panel surya menggunakan pembagi tegangan `2×10 kΩ`, komunikasi dua arah **MQTT WebSockets (HiveMQ)** ke dashboard web HTML5, serta simulasi virtual **Wokwi**.

## Tim Pengembang (Kelompok 2 — TI 2024J)
- **Faqih Rafasha Argandhi** (`25051204263`) — Ketua / Corresponding Author
- **Bagus Chandra Priyatna** (`25051204299`)
- **Rakha Hilmy Putra Permana** (`25051204335`)

## Struktur Repositori
- [`smart_solar_pju_mosfet.ino`](smart_solar_pju_mosfet.ino) — Firmware ESP32 non-blocking (`millis()`), histeresis LDR (`1950`/`1500`) + jeda stabilisasi 5 detik, PWM gamma 1 kHz 8-bit (`ECO 45%` → duty `52/255`), diagnostik panel surya (`GPIO 33`), tombol override lokal (`GPIO 13`), dan telemetri MQTT + LWT.
- [`dashboard_pju.html`](dashboard_pju.html) — Dashboard web mandiri (HTML5/CSS3/JS + `MQTT.js` v5.10.1 via WSS `8884`) dengan grafik 60 detik, kontrol mode `AUTO / ON / ECO / OFF`, slider PWM `10%–100%`, banner peringatan panel, dan ekspor log CSV.
- [`wokwi/`](wokwi/) — Paket simulasi virtual Wokwi (`sketch.ino`, `diagram.json`, `libraries.txt`, `README.md`) dengan topik MQTT identik melalui `Wokwi-GUEST`.
- [`DIGI_Journal_Submission/`](DIGI_Journal_Submission/) — Paket publikasi untuk **DIGI – Digital Innovation for Global Impact**:
  - `Artikel_DIGI_Smart_Solar_PJU_Kelompok_2 (final).docx` & `Artikel_DIGI_Smart_Solar_PJU_Kelompok_2.docx` (identik; berbasis `DIGI_Template_2026.docx`, 13 halaman, Bahasa Inggris + Abstrak dwi-bahasa EN/ID, 26 referensi IEEE terhubung **Mendeley Cite** aktif, bebas nama dosen) — **wajib unggah format `.docx` ke OJS (bukan `.pdf`)**
  - `Artikel_DIGI_Smart_Solar_PJU_Kelompok_2 (final).pdf` (pratinjau tata letak saja)
  - `references_digi.ris` & `references_digi.bib` (siap impor ke Mendeley / Zotero)
  - `Panduan_Submit_OJS_DIGI.md` (metadata copy-paste & panduan upload OJS)
- `Laporan_Akhir_Smart_Solar_PJU_Kelompok_2.docx` / `.pdf` — Laporan akhir proyek mata kuliah IoT.
- `Artikel_Ilmiah_Smart_Solar_PJU_Kelompok_2.docx` / `.pdf` — Draft artikel ilmiah awal (Bahasa Indonesia).
- `Proposal_UAS_Smart_Solar_PJU_IoT_Kelompok_2.pdf` & `Daftar Komponen Tambahan Smart Solar PJU (1).pdf` — Proposal dan daftar komponen awal.
- `miniatur_3d_smart_solar_pju.html` & `panduan_3d_*.html` — Panduan perakitan dan visualisasi 3D interaktif.

## Peta Pin ESP32 (Implementasi Akhir)
| Komponen | Pin ESP32 / Jalur | Keterangan |
| :--- | :--- | :--- |
| Modul Sensor Cahaya LDR 4-Pin | `GPIO 34` (ADC1), `VCC → 3V3` | Ambang `LEVEL_ON ≥ 1950` (48%), `LEVEL_OFF ≤ 1500` (37%), jeda 5 detik |
| Pembagi Tegangan Panel `2×10 kΩ` | `GPIO 33` (ADC1) | Skala 1:2 (maks. 6,60 V) pasca dioda Schottky `1N5819` |
| Push Button Lokal | `GPIO 13` (`INPUT_PULLUP`) | Siklus *Offline-First*: `AUTO → ON → ECO → OFF → AUTO` (debounce 50 ms) |
| Modul Relay 5V (CH1) | `GPIO 26` (IN1, jumper `H`) | Saklar isolasi jalur daya baterai `18650` ke beban LED |
| Driver MOSFET PWM D4184 | `GPIO 25` (PWM 1 kHz 8-bit) | Peredupan gamma kuadratik (`ON 100%` = 255, `ECO 45%` = 52) |
| Jalur Energi Surya | `PV 6V 1W → 1N5819 → TP4056 → 18650` | Menyuplai beban LED 5 mm + resistor `220 Ω` (ESP32 & koil relay via USB-C 5V) |
