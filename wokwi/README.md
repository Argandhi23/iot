# Simulasi Wokwi — Smart Solar PJU (Kelompok 2 TI 2024J UNESA)

Paket ini berisi rancangan simulasi virtual pada [Wokwi](https://wokwi.com/) yang menyalin pemetaan pin, logika histeresis, pewaktu anti-kedip 5 detik, diagnostik lintas-sensor panel surya, peredupan PWM gamma, tombol lokal *Offline-First*, dan topik MQTT dari firmware fisik (`smart_solar_pju_mosfet.ino`) agar langsung terhubung dengan `dashboard_pju.html`.

## Daftar Berkas
- `sketch.ino` — Firmware ESP32 versi Wokwi (`WiFi.begin("Wokwi-GUEST", "", 6)`), topik MQTT identik (`ti2024j/kel2/pju01/telemetry`, `cmd`, `status`).
- `diagram.json` — Skema rangkaian virtual ESP32 DevKitC V4 + Photoresistor LDR (`GPIO 34`) + Slide Potentiometer simulasi Panel Surya 2×10 kΩ (`GPIO 33`) + Relay Module NPN Active-HIGH (`GPIO 26`) + LED Indikator Relay + LED Kuning PJU PWM (`GPIO 25`) + Push Button Override (`GPIO 13`).
- `libraries.txt` — Daftar pustaka Wokwi (`PubSubClient`).

## Cara Menjalankan di Wokwi
1. Buka [https://wokwi.com/projects/new/esp32](https://wokwi.com/projects/new/esp32).
2. Ganti seluruh isi tab `sketch.ino` dengan isi berkas `wokwi/sketch.ino`.
3. Buka tab `diagram.json`, lalu ganti seluruh isinya dengan isi berkas `wokwi/diagram.json`.
4. Klik tab **Library Manager** (atau buat tab `libraries.txt`), lalu pastikan `PubSubClient` terdaftar (atau tempel isi `wokwi/libraries.txt`).
5. Tekan tombol **Play (Start Simulation)**.
6. Buka `dashboard_pju.html` di peramban (mode **Live MQTT**) — data telemetri dari Wokwi akan langsung masuk ke dashboard, dan tombol `AUTO / ON / ECO / OFF` serta slider `PWM` pada dashboard dapat mengendalikan simulasi secara langsung.

## Skenario Uji Cepat di Wokwi
- **Siang Normal (`CHARGING_OK`)**: Klik sensor LDR (`ldr1`), atur lux tinggi (misal `500–1000 lux`, gelap `< 37%`), geser slider `pot_solar` ke kanan (`>= 4,20 V`). Lampu padam dan status panel `CHARGING_OK`.
- **Anomali Panel (`WARNING_CHECK_PANEL`)**: Pertahankan LDR terang (`ADC < 1200`), lalu geser `pot_solar` ke kiri (`< 1,50 V`). Banner peringatan panel otomatis muncul di Serial Monitor dan `dashboard_pju.html`.
- **Malam Otomatis + Jeda 5 Detik**: Turunkan lux pada LDR hingga `ADC >= 1950` (`>= 48%` gelap) dan tahan selama 5 detik -> Relay CH1 (LED hijau) dan Lampu PJU PWM (LED kuning) menyala `100%`.
- **Peredupan `ECO` & Tombol Lokal `G13`**: Klik tombol biru `MODE G13` berulang kali untuk menguji siklus `AUTO -> ON (100%) -> ECO (45%) -> OFF -> AUTO`, atau ketik `ON`, `ECO`, `OFF`, `AUTO`, `PWM:30` pada Serial Monitor.

## Memperbarui Tautan pada Lampiran 3 Laporan
Setelah proyek disimpan di akun Wokwi Anda (tombol **Save** -> salin URL `https://wokwi.com/projects/...`), ganti tautan placeholder pada **Lampiran 3** di berkas `.docx` laporan akhir serta ganti ilustrasi rangkaian dengan tangkapan layar simulasi aktif dari peramban Anda.
