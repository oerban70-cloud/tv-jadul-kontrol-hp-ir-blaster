/*
 * Remote TV dari HP — ESP32-C3 + IR Blaster
 * Video YouTube (Short): https://youtube.com/shorts/sZ5mr1VMR7g
 * Video tutorial lengkap: https://www.youtube.com/watch?v=q1-We0gpafc
 * Channel: Sagalana — https://www.youtube.com/@sagalana8347
 *
 * Cara kerja:
 *   ESP32-C3 membuka halaman tombol remote di browser HP lewat WiFi.
 *   Tombol yang ditekan diterjemahkan menjadi kode inframerah NEC
 *   38 kHz di GPIO4, menggerakkan transistor 2N2222, lalu LED
 *   inframerah berkedip persis seperti remote TV asli.
 *
 * Rangkaian (sama persis dengan schematic.png):
 *   Adaptor USB 5V  -> pin 5V dan GND ESP32-C3
 *   GPIO4 -> resistor 220 ohm -> basis 2N2222 (NPN)
 *   Emitor 2N2222   -> GND
 *   Kolektor 2N2222 -> katoda LED inframerah 940 nm
 *   Anoda LED IR    -> resistor 100 ohm -> 5V
 *
 * PENTING: kode NEC tiap merek TV berbeda. Tabel di bawah adalah
 * contoh remote NEC generik (alamat 0x00). Ganti alamat dan perintah
 * sesuai TV kamu — baca kode remote aslimu dengan penerima TSOP
 * dan contoh ReceiveDemo library IRremote, lalu salin angkanya.
 */

#include <WiFi.h>
#include <WebServer.h>
#include <IRremote.hpp>

// ---------------- Konfigurasi ----------------
static const char *WIFI_SSID = "NAMA_WIFI_RUMAH";
static const char *WIFI_PASS = "KATA_SANDI_WIFI";
static const char *AP_NAME = "RemoteTV-ESP32";   // mode cadangan
static const uint8_t IR_SEND_PIN = 4;            // GPIO4 -> R220 -> basis
static const uint32_t WIFI_TIMEOUT_MS = 15000;   // lalu pindah mode AP
static const uint8_t IR_REPEATS = 0;             // ulangan rangka NEC

// Tabel tombol: nama URL, label halaman, alamat NEC, perintah NEC.
// Contoh generik alamat 0x00 — WAJIB diganti sesuai merek TV kamu.
struct TombolRemote {
  const char *id;
  const char *label;
  uint16_t alamat;
  uint16_t perintah;
};
static const TombolRemote TOMBOL[] = {
  {"power",  "Power",    0x00, 0x45},
  {"volup",  "Volume +", 0x00, 0x46},
  {"voldn",  "Volume -", 0x00, 0x47},
  {"chup",   "Channel +", 0x00, 0x44},
  {"chdn",   "Channel -", 0x00, 0x40},
  {"mute",   "Mute",     0x00, 0x43},
};
static const size_t JUMLAH_TOMBOL = sizeof(TOMBOL) / sizeof(TOMBOL[0]);

static WebServer server(80);

// ---------------- Halaman tombol ----------------
static String halamanRemote() {
  String html = F("<!DOCTYPE html><html lang=\"id\"><head>"
                  "<meta charset=\"utf-8\">"
                  "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">"
                  "<title>Remote TV ESP32-C3</title><style>"
                  "body{font-family:sans-serif;background:#111;color:#fff;text-align:center}"
                  "button{display:block;width:80%;margin:14px auto;padding:22px;"
                  "font-size:24px;border:0;border-radius:16px;background:#1e88e5;color:#fff}"
                  "</style></head><body><h1>Remote TV</h1>");
  for (size_t i = 0; i < JUMLAH_TOMBOL; i++) {
    html += F("<form action=\"/kirim\" method=\"get\">"
              "<input type=\"hidden\" name=\"t\" value=\"");
    html += TOMBOL[i].id;
    html += F("\"><button type=\"submit\">");
    html += TOMBOL[i].label;
    html += F("</button></form>");
  }
  html += F("</body></html>");
  return html;
}

static void tanganiAkar() {
  server.send(200, "text/html", halamanRemote());
}

// Tekan tombol -> kirim rangka NEC lewat LED inframerah.
static void tanganiKirim() {
  String id = server.arg("t");
  for (size_t i = 0; i < JUMLAH_TOMBOL; i++) {
    if (id == TOMBOL[i].id) {
      IrSender.sendNEC(TOMBOL[i].alamat, TOMBOL[i].perintah, IR_REPEATS);
      Serial.printf("Kirim NEC %s alamat 0x%02X perintah 0x%02X\n",
                    TOMBOL[i].label, TOMBOL[i].alamat, TOMBOL[i].perintah);
      server.sendHeader("Location", "/");
      server.send(303, "text/plain", "OK");
      return;
    }
  }
  server.send(404, "text/plain", "Tombol tidak dikenal");
}

// ---------------- WiFi: STA, cadangan AP ----------------
static void mulaiWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  uint32_t mulai = millis();
  while (WiFi.status() != WL_CONNECTED &&
         millis() - mulai < WIFI_TIMEOUT_MS) {
    delay(250);
    Serial.print('.');
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print(F("Terhubung WiFi, buka http://"));
    Serial.println(WiFi.localIP());
  } else {
    // WiFi rumah tidak terjangkau: ESP32-C3 jadi hotspot sendiri,
    // HP menyambung ke AP ini lalu membuka 192.168.4.1.
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_NAME);
    Serial.print(F("Mode AP \""));
    Serial.print(AP_NAME);
    Serial.print(F("\", buka http://"));
    Serial.println(WiFi.softAPIP());
  }
}

void setup() {
  Serial.begin(115200);
  IrSender.begin(IR_SEND_PIN);  // carrier NEC 38 kHz di GPIO4
  mulaiWiFi();
  server.on("/", tanganiAkar);
  server.on("/kirim", tanganiKirim);
  server.begin();
  Serial.println(F("Remote TV siap. Arahkan LED IR ke sensor TV."));
}

void loop() {
  server.handleClient();
}
