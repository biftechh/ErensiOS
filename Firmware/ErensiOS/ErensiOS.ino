/*
 * ===========================================================================
 *  ErensiOS - ESP32 Wireless Security Lab
 *  Ana firmware dosyasi
 * ===========================================================================
 *
 *  Donanim : ESP32-WROOM-32 (klasik ESP32 Dev Module), 4 MB Flash
 *  Surum   : 0.1.0
 *
 *  ONEMLI - KAPSAM:
 *  Bu firmware; pasif Wi-Fi/BLE/BT-Classic tarama, kanal analizi ve kendi
 *  erisim noktanizin durumunu izlemek icin bir "wireless lab" paneli sunar.
 *  Baskasinin cihazlarina yonelik baglanti kesme (deauth), sahte ag ile
 *  kimlik bilgisi toplama veya BLE/BT spam/flood gibi saldiri ozellikleri
 *  KASITLI OLARAK bulunmaz. Bu panel yalnizca KENDI cihazlariniz ve ACIKCA
 *  izin verilen test ortamlariniz icindir.
 *
 *  Performans ilkeleri:
 *   - loop() icinde delay() YOKTUR (yalnizca cok kisa, mikrosaniye
 *     mertebesinde yield noktalari haric).
 *   - Wi-Fi taramasi async (WiFi.scanNetworks(true)) calisir.
 *   - BLE taramasi ayri bir FreeRTOS gorevinde (Core 0) calisir.
 *   - Web sunucusu (WebServer.h, senkron) Core 1 / loop() icinde,
 *     taramalarla YARISMADAN calisir.
 *   - Tum HTML/CSS/JS flash'a (PROGMEM) gomulmustur; SPIFFS/LittleFS
 *     yukleme adimi GEREKMEZ -> Android+OTG ile tek adimda kurulum.
 *
 * ===========================================================================
 */

#include <WiFi.h>
#include <WebServer.h>
#include <esp_system.h>
#include <esp_chip_info.h>

#include "WiFiScanner.h"
#include "BLEScanner.h"
#include "WebContent.h"

// ---------------------------------------------------------------------------
// Yapilandirma
// ---------------------------------------------------------------------------
static const char* AP_SSID     = "ErensiOS";
static const char* AP_PASSWORD = "erensiadmin";
static const uint8_t AP_CHANNEL = 6;      // 1-13 arasi sabit kanal
static const uint8_t AP_MAX_CONN = 4;     // dusuk RAM icin baglanti sinirlandirildi

WebServer server(80);

// ---------------------------------------------------------------------------
// Yardimci: JSON string olusturmak icin kucuk, bagimliliksiz yardimcilar.
// (ArduinoJson gibi harici bir kutuphane EKLENMEDI; gereksiz bagimlilik
//  azaltilarak flash/RAM tasarrufu saglandi.)
// ---------------------------------------------------------------------------
static void jsonEscape(const char* in, String& out) {
  for (const char* p = in; *p; p++) {
    switch (*p) {
      case '"':  out += "\\\""; break;
      case '\\': out += "\\\\"; break;
      case '\n': out += " ";    break;
      case '\r': break;
      default:
        if ((uint8_t)*p < 0x20) { /* kontrol karakterlerini atla */ }
        else out += *p;
    }
  }
}

// ---------------------------------------------------------------------------
// HTTP Handlers - Statik dosyalar
// ---------------------------------------------------------------------------
void handleIndex() {
  server.send_P(200, "text/html", INDEX_HTML);
}

void handleStyleCss() {
  server.send_P(200, "text/css", STYLE_CSS);
}

void handleAppJs() {
  server.send_P(200, "application/javascript", APP_JS);
}

void handleNotFound() {
  server.send(404, "text/plain", "404 - Bulunamadi");
}

// ---------------------------------------------------------------------------
// HTTP Handlers - /api/status
// ---------------------------------------------------------------------------
void handleApiStatus() {
  esp_chip_info_t chipInfo;
  esp_chip_info(&chipInfo);

  String json;
  json.reserve(400);
  json += "{";
  json += "\"ap_ssid\":\""; json += AP_SSID; json += "\",";
  json += "\"ap_channel\":"; json += String(AP_CHANNEL); json += ",";
  json += "\"ap_clients\":"; json += String(WiFiScanner.apClientCount()); json += ",";
  json += "\"ap_ip\":\""; json += WiFiScanner.apIp().toString(); json += "\",";
  json += "\"ap_mac\":\""; json += WiFiScanner.apMac(); json += "\",";
  json += "\"uptime_s\":"; json += String(millis() / 1000UL); json += ",";
  json += "\"free_heap\":"; json += String(ESP.getFreeHeap()); json += ",";
  json += "\"wifi_scanning\":"; json += (WiFiScanner.isScanning() ? "true" : "false"); json += ",";
  json += "\"ble_scanning\":"; json += (BLEScanner.isBleScanning() ? "true" : "false"); json += ",";
  json += "\"chip_model\":\""; json += (chipInfo.model == CHIP_ESP32 ? "ESP32" : "ESP32-ailesi"); json += "\",";
  json += "\"flash_mb\":"; json += String(ESP.getFlashChipSize() / (1024 * 1024)); json += ",";
  json += "\"cpu_mhz\":"; json += String(ESP.getCpuFreqMHz()); json += ",";
  json += "\"sdk_version\":\""; json += ESP.getSdkVersion(); json += "\"";
  json += "}";

  server.send(200, "application/json", json);
}

// ---------------------------------------------------------------------------
// HTTP Handlers - Wi-Fi
// ---------------------------------------------------------------------------
void handleWifiScanStart() {
  WiFiScanner.startScan();
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleWifiScanStop() {
  WiFiScanner.stopScan();
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleWifiScanResults() {
  String json;
  json.reserve(1600);
  json += "{\"scanning\":";
  json += (WiFiScanner.isScanning() ? "true" : "false");
  json += ",\"networks\":[";

  int n = WiFiScanner.resultCount();
  for (int i = 0; i < n; i++) {
    const WifiNetworkInfo& net = WiFiScanner.result(i);
    if (i > 0) json += ",";
    json += "{\"ssid\":\"";
    { String esc; jsonEscape(net.ssid, esc); json += esc; }
    json += "\",\"bssid\":\""; json += net.bssid;
    json += "\",\"rssi\":"; json += String(net.rssi);
    json += ",\"channel\":"; json += String(net.channel);
    json += ",\"enc\":\""; json += net.enc;
    json += "\"}";
  }
  json += "]}";

  server.send(200, "application/json", json);
}

// ---------------------------------------------------------------------------
// HTTP Handlers - BLE
// ---------------------------------------------------------------------------
void handleBleScanStart() {
  BLEScanner.startBleScan();
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleBleScanStop() {
  BLEScanner.stopBleScan();
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleBleScanResults() {
  static BleDeviceInfo buf[BLE_SCAN_MAX_RESULTS];
  int n = BLEScanner.copyBleResults(buf, BLE_SCAN_MAX_RESULTS);

  String json;
  json.reserve(1400);
  json += "{\"scanning\":";
  json += (BLEScanner.isBleScanning() ? "true" : "false");
  json += ",\"devices\":[";

  for (int i = 0; i < n; i++) {
    if (i > 0) json += ",";
    json += "{\"name\":\"";
    { String esc; jsonEscape(buf[i].name, esc); json += esc; }
    json += "\",\"mac\":\""; json += buf[i].mac;
    json += "\",\"rssi\":"; json += String(buf[i].rssi);
    json += ",\"adv_type\":\""; json += buf[i].advType;
    json += "\"}";
  }
  json += "]}";

  server.send(200, "application/json", json);
}

// ---------------------------------------------------------------------------
// HTTP Handlers - Bluetooth Classic
// ---------------------------------------------------------------------------
void handleBtcDiscoverStart() {
  BLEScanner.startClassicDiscovery();
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleBtcDiscoverResults() {
  static BtClassicDeviceInfo buf[BTC_SCAN_MAX_RESULTS];
  int n = BLEScanner.copyClassicResults(buf, BTC_SCAN_MAX_RESULTS);

  String json;
  json.reserve(800);
  json += "{\"discovering\":";
  json += (BLEScanner.isClassicDiscovering() ? "true" : "false");
  json += ",\"devices\":[";

  for (int i = 0; i < n; i++) {
    if (i > 0) json += ",";
    json += "{\"name\":\"";
    { String esc; jsonEscape(buf[i].name, esc); json += esc; }
    json += "\",\"mac\":\""; json += buf[i].mac;
    json += "\",\"rssi\":"; json += String(buf[i].rssi);
    json += "}";
  }
  json += "]}";

  server.send(200, "application/json", json);
}

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("=== ErensiOS v0.1.0 baslatiliyor ===");

  // AP + STA modu: STA, Wi-Fi taramasi (scanNetworks) icin gereklidir.
  WiFi.mode(WIFI_MODE_APSTA);

  WiFi.softAP(AP_SSID, AP_PASSWORD, AP_CHANNEL, /*ssid_hidden=*/0, AP_MAX_CONN);
  delay(100); // AP arayuzunun ayaga kalkmasi icin TEK SEFERLIK kisa bekleme

  IPAddress apIp = WiFi.softAPIP();
  Serial.print("AP IP adresi: ");
  Serial.println(apIp);
  Serial.print("AP SSID: ");
  Serial.println(AP_SSID);

  WiFiScanner.begin();
  WiFiScanner.setApInfo(AP_SSID, AP_CHANNEL);

  BLEScanner.begin();

  // --- Web sunucu rotalari ---
  server.on("/", HTTP_GET, handleIndex);
  server.on("/style.css", HTTP_GET, handleStyleCss);
  server.on("/app.js", HTTP_GET, handleAppJs);

  server.on("/api/status", HTTP_GET, handleApiStatus);

  server.on("/api/wifi/scan/start", HTTP_POST, handleWifiScanStart);
  server.on("/api/wifi/scan/stop", HTTP_POST, handleWifiScanStop);
  server.on("/api/wifi/scan/results", HTTP_GET, handleWifiScanResults);

  server.on("/api/ble/scan/start", HTTP_POST, handleBleScanStart);
  server.on("/api/ble/scan/stop", HTTP_POST, handleBleScanStop);
  server.on("/api/ble/scan/results", HTTP_GET, handleBleScanResults);

  server.on("/api/btc/discover/start", HTTP_POST, handleBtcDiscoverStart);
  server.on("/api/btc/discover/results", HTTP_GET, handleBtcDiscoverResults);

  server.onNotFound(handleNotFound);

  server.begin();
  Serial.println("Web sunucu baslatildi: http://192.168.4.1/");
  Serial.println("=== Kurulum tamamlandi ===");
}

// ---------------------------------------------------------------------------
// loop() - ASLA bloklamaz: delay() yok, her cagri kisa surer.
// ---------------------------------------------------------------------------
void loop() {
  server.handleClient();   // gelen HTTP isteklerini isler (non-blocking)
  WiFiScanner.handle();    // Wi-Fi tarama durumunu kontrol eder (non-blocking)
  BLEScanner.handle();     // BT Classic kesif suresini kontrol eder (non-blocking)

  // CPU'yu diger FreeRTOS gorevlerine (BLE tarama gorevi, WiFi/BT yigini)
  // birakmak icin minimal yield. delay(0) == taskYIELD() benzeri davranir.
  yield();
}
