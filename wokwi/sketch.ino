/*
 * ============================================================================
 * Smart Solar PJU IoT — Simulasi Wokwi (ESP32 + LDR + Panel Surya + Relay + PWM)
 * Kelompok 2 — S1 Teknik Informatika UNESA (TI 2024J)
 * ============================================================================
 * Arsitektur : Offline-First (Lampu & tombol tetap jalan walau WiFi/MQTT putus)
 * Topik MQTT : Sama persis dengan firmware fisik & dashboard_pju.html:
 *              - Telemetri : ti2024j/kel2/pju01/telemetry
 *              - Perintah  : ti2024j/kel2/pju01/cmd
 *              - Status    : ti2024j/kel2/pju01/status
 *
 * PEMETAAN PIN SIMULASI WOKWI (Identik dengan Perangkat Keras Final):
 * - GPIO 34 : AO wokwi-photoresistor-sensor (Sensor Cahaya LDR; makin gelap -> ADC tinggi)
 * - GPIO 33 : SIG wokwi-slide-potentiometer (Simulasi Pembagi Tegangan 2x10kOhm Panel Surya 0..6,60V)
 * - GPIO 26 : IN wokwi-relay-module (NPN Active-HIGH) + LED Hijau indikator jalur daya Relay CH1
 * - GPIO 25 : LED Kuning PJU + Resistor 220 Ohm (Simulasi Peredupan PWM Gamma MOSFET D4184)
 * - GPIO 13 : Push Button Manual Override (INPUT_PULLUP -> GND, siklus AUTO->ON->ECO->OFF)
 *
 * PERINTAH SERIAL MONITOR (115200 baud) / MQTT CMD:
 *   ON / ECO / OFF / AUTO / PWM:10..100
 * ============================================================================
 */

#include <WiFi.h>
#include <PubSubClient.h>

// ===================== 1. KONFIGURASI WIFI WOKWI & MQTT =====================
const char* WIFI_SSID   = "Wokwi-GUEST";
const char* WIFI_PASS   = "";
const int   WIFI_CHAN   = 6; // Channel 6 mempercepat koneksi WiFi virtual Wokwi

const char* MQTT_HOST   = "broker.hivemq.com";
const int   MQTT_PORT   = 1883;

const char* TOPIC_TELE  = "ti2024j/kel2/pju01/telemetry";
const char* TOPIC_CMD   = "ti2024j/kel2/pju01/cmd";
const char* TOPIC_STAT  = "ti2024j/kel2/pju01/status";

// ===================== 2. KONFIGURASI PIN HARDWARE =====================
const int PIN_LDR       = 34;  // AO Modul Photoresistor (LDR)
const int PIN_SOLAR_ADC = 33;  // SIG Slide Potentiometer (Simulasi Pembagi 2x10kOhm)
const int PIN_RELAY     = 26;  // IN Modul Relay (transistor: "npn" -> Active-HIGH)
const int PIN_MOSFET    = 25;  // PWM LED PJU (Simulasi Driver MOSFET D4184)
const int PIN_BUTTON    = 13;  // Push Button Manual Override (INPUT_PULLUP)

const bool USE_SOLAR_DIVIDER = true;
const bool RELAY_ACTIVE_LOW  = false; // NPN Active-HIGH -> HIGH = ON
const bool DARK_IS_HIGH      = true;  // wokwi-photoresistor-sensor: gelap -> AO tinggi

// ===================== 3. HISTERESIS & ANTI-KEDIP =====================
// Sama persis dengan firmware fisik final:
// - Gelap >= 48% (ADC >= 1950) stabil 5 detik -> Lampu NYALA 100%
// - Terang <= 37% (ADC <= 1500) stabil 5 detik -> Lampu MATI
const int LEVEL_ON  = 1950;
const int LEVEL_OFF = 1500;
const unsigned long STABLE_MS = 5000;
const int ADC_SAMPLES = 16;

// ===================== 4. VARIABEL SISTEM =====================
WiFiClient espClient;
PubSubClient mqtt(espClient);

String modeStr = "AUTO"; // "AUTO", "ON", "ECO", "OFF"
bool lampOn = false;
int  pwmPct = 0;         // 0..100% (45% saat mode ECO)

bool pendingTarget = false;
bool hasPending = false;
unsigned long pendingStart = 0;

unsigned long lastLoopPrint = 0;
unsigned long lastMqttTry   = 0;
unsigned long lastWifiTry   = 0;

// Debounce tombol fisik G13
int lastBtnRead = HIGH;
int btnState = HIGH;
unsigned long lastDebounce = 0;

// ===================== 5. FUNGSI PWM GAMMA (CORE 2.x & 3.x AMAN) =====================
void writeMosfetPwm(int pct) {
  pct = constrain(pct, 0, 100);
  int duty = 0;
  if (pct > 0) {
    // Koreksi gamma kuadratik agar perbedaan ECO (45%) vs ON (100%) tampak jelas
    float norm = pct / 100.0f;
    duty = (int)(norm * norm * 255.0f + 0.5f);
    if (duty < 10) duty = 10;
  }
#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
  ledcWrite(PIN_MOSFET, duty);
#else
  ledcWrite(0, duty);
#endif
}

void applyOutput(bool on, int targetPct) {
  lampOn = on;
  pwmPct = on ? constrain(targetPct, 10, 100) : 0;

  // Relay CH1 memutus/menyambung jalur daya utama
  int outVal = RELAY_ACTIVE_LOW ? (on ? LOW : HIGH) : (on ? HIGH : LOW);
  digitalWrite(PIN_RELAY, outVal);

  // PWM mengatur tingkat kecerahan lampu PJU
  writeMosfetPwm(pwmPct);
}

// ===================== 6. BACA SENSOR LDR & PANEL SURYA =====================
int readAvgAdc(int pin) {
  long total = 0;
  for (int i = 0; i < ADC_SAMPLES; i++) {
    total += analogRead(pin);
    delayMicroseconds(250);
  }
  return (int)(total / ADC_SAMPLES);
}

int lastSolarRaw = 0;
float readSolarVoltage() {
  if (!USE_SOLAR_DIVIDER) { lastSolarRaw = 0; return 0.0f; }
  int raw = readAvgAdc(PIN_SOLAR_ADC);
  lastSolarRaw = raw;
  // Faktor 2.0 merepresentasikan pembagi tegangan 10kOhm + 10kOhm (0..6.60V)
  float vPin = (raw / 4095.0f) * 3.30f;
  float vPanel = vPin * 2.0f;
  return (vPanel < 0.08f) ? 0.0f : vPanel;
}

// ===================== 7. PERINTAH (MQTT / SERIAL / TOMBOL) =====================
void processCommand(String msg, const char* sourceTag) {
  msg.trim();
  msg.toUpperCase();
  if (msg.length() == 0) return;

  if (msg == "AUTO") {
    modeStr = "AUTO";
    hasPending = false;
  } else if (msg == "ON") {
    modeStr = "ON";
    hasPending = false;
    applyOutput(true, 100);
  } else if (msg == "ECO") {
    modeStr = "ECO";
    hasPending = false;
    applyOutput(true, 45);
  } else if (msg == "OFF") {
    modeStr = "OFF";
    hasPending = false;
    applyOutput(false, 0);
  } else if (msg.startsWith("PWM:")) {
    int p = constrain(msg.substring(4).toInt(), 10, 100);
    modeStr = (p <= 50) ? "ECO" : "ON";
    hasPending = false;
    applyOutput(true, p);
  } else {
    Serial.printf("[%s] Perintah tidak dikenal: %s (pakai: AUTO / ON / ECO / OFF / PWM:45)\n",
                  sourceTag, msg.c_str());
    return;
  }
  Serial.printf("[%s] Mode=%s | Lampu=%s | PWM=%d%%\n",
                sourceTag, modeStr.c_str(), lampOn ? "ON" : "OFF", pwmPct);
}

void onMqttMessage(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
  processCommand(msg, "MQTT CMD");
}

void handleSerialCommand() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    processCommand(cmd, "SERIAL");
  }
}

void handleButton() {
  int reading = digitalRead(PIN_BUTTON);
  if (reading != lastBtnRead) lastDebounce = millis();
  if ((millis() - lastDebounce) > 50) {
    if (reading != btnState) {
      btnState = reading;
      if (btnState == LOW) {
        // Siklus 4 mode Offline-First: AUTO -> ON (100%) -> ECO (45%) -> OFF -> AUTO
        if (modeStr == "AUTO")     processCommand("ON",   "TOMBOL G13");
        else if (modeStr == "ON")  processCommand("ECO",  "TOMBOL G13");
        else if (modeStr == "ECO") processCommand("OFF",  "TOMBOL G13");
        else                       processCommand("AUTO", "TOMBOL G13");
      }
    }
  }
  lastBtnRead = reading;
}

// ===================== 8. WIFI & MQTT (NON-BLOCKING OFFLINE-FIRST) =====================
void publishTelemetry(int adcLdr, int levelDark, float solarV, const char* panelHealth) {
  if (!mqtt.connected()) return;
  char payload[320];
  snprintf(payload, sizeof(payload),
    "{\"adc\":%d,\"level\":%d,\"lamp\":%s,\"pwm\":%d,\"mode\":\"%s\","
    "\"solar_v\":%.2f,\"panel_health\":\"%s\","
    "\"rssi\":%d,\"uptime_s\":%lu}",
    adcLdr, levelDark, lampOn ? "true" : "false", pwmPct, modeStr.c_str(),
    solarV, panelHealth,
    WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : 0,
    millis() / 1000UL
  );
  mqtt.publish(TOPIC_TELE, payload, true);
}

void keepConnected() {
  unsigned long now = millis();
  if (WiFi.status() != WL_CONNECTED) {
    if (now - lastWifiTry > 15000) {
      lastWifiTry = now;
      wl_status_t st = WiFi.status();
      if (st == WL_CONNECT_FAILED || st == WL_NO_SSID_AVAIL || st == WL_CONNECTION_LOST) {
        WiFi.disconnect(false);
        WiFi.begin(WIFI_SSID, WIFI_PASS, WIFI_CHAN);
      }
    }
    return;
  }
  if (!mqtt.connected() && (now - lastMqttTry > 5000)) {
    lastMqttTry = now;
    // Gunakan esp_random() agar Client ID unik di setiap sesi Wokwi (MAC virtual Wokwi statis)
    String cid = "ESP32-SolarPJU-Wokwi-" + String((uint32_t)esp_random(), HEX);
    if (mqtt.connect(cid.c_str(), TOPIC_STAT, 1, true, "offline")) {
      mqtt.publish(TOPIC_STAT, "online", true);
      mqtt.subscribe(TOPIC_CMD);
      Serial.println("[MQTT] Terhubung ke broker.hivemq.com (Wokwi Live)!");
    }
  }
}

// ===================== 9. SETUP & LOOP UTAMA =====================
void setup() {
  Serial.begin(115200);
  delay(200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_SOLAR_ADC, INPUT);

  // Inisialisasi PWM 1000 Hz 8-bit (aman untuk ESP32 Core 2.x & 3.x)
#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
  ledcAttach(PIN_MOSFET, 1000, 8);
#else
  ledcSetup(0, 1000, 8);
  ledcAttachPin(PIN_MOSFET, 0);
#endif

  applyOutput(false, 0);

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS, WIFI_CHAN);
  mqtt.setBufferSize(512);
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(onMqttMessage);

  Serial.println("\n============================================================");
  Serial.println("  SIMULASI WOKWI — SMART SOLAR PJU (KELOMPOK 2 TI 2024J)    ");
  Serial.println("============================================================");
  Serial.println("Pin: LDR=G34 | SolarPot=G33 | Relay=G26 | PWM=G25 | Btn=G13");
  Serial.println("Geser lux pada LDR & slider potensiometer Panel Surya.");
  Serial.println("Ketik perintah Serial: ON / ECO / OFF / AUTO / PWM:30");
}

void loop() {
  handleButton();
  handleSerialCommand();
  keepConnected();
  if (mqtt.connected()) mqtt.loop();

  int adcLdr = readAvgAdc(PIN_LDR);
  int darkLevel = DARK_IS_HIGH ? adcLdr : (4095 - adcLdr);
  float solarV = readSolarVoltage();

  // Diagnostik lintas-sensor Panel Surya
  const char* panelHealth = "OFF";
  if (USE_SOLAR_DIVIDER) {
    if (darkLevel < 1200 && solarV < 1.5f) panelHealth = "WARNING_CHECK_PANEL";
    else if (solarV >= 4.2f)               panelHealth = "CHARGING_OK";
    else                                   panelHealth = "OK_STANDBY";
  }

  // Logika Otomatis Siang/Malam + Histeresis + Anti-Kedip 5 Detik (Offline-First)
  if (modeStr == "AUTO") {
    bool wantChange = false;
    bool target = lampOn;
    if (!lampOn && darkLevel >= LEVEL_ON)  { wantChange = true; target = true;  }
    if (lampOn  && darkLevel <= LEVEL_OFF) { wantChange = true; target = false; }

    if (wantChange) {
      if (!hasPending || pendingTarget != target) {
        hasPending = true;
        pendingTarget = target;
        pendingStart = millis();
      } else if (millis() - pendingStart >= STABLE_MS) {
        applyOutput(target, target ? 100 : 0);
        hasPending = false;
        Serial.println(target ? "[AUTO] Gelap stabil 5 dtk -> Lampu NYALA 100%"
                              : "[AUTO] Terang stabil 5 dtk -> Lampu MATI");
      }
    } else {
      hasPending = false;
    }
  }

  // Cetak status tiap 1 detik ke Serial Monitor & kirim telemetri MQTT
  if (millis() - lastLoopPrint >= 1000) {
    lastLoopPrint = millis();
    int darkPct = map(constrain(darkLevel, 0, 4095), 0, 4095, 0, 100);
    Serial.printf("LDR=%4d (Gelap %3d%%) | Lampu=%-3s | PWM=%3d%% | Mode=%-4s | Panel=%.2fV [sADC=%4d] (%s) | WiFi=%s | MQTT=%s\n",
      adcLdr, darkPct, lampOn ? "ON" : "OFF", pwmPct, modeStr.c_str(),
      solarV, lastSolarRaw, panelHealth,
      WiFi.status() == WL_CONNECTED ? "OK" : "--",
      mqtt.connected() ? "OK" : "--"
    );
    publishTelemetry(adcLdr, darkLevel, solarV, panelHealth);
  }
  delay(10); // Menjaga kelancaran simulasi Wokwi tanpa mengganggu debounce 50 ms
}
