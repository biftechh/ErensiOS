/*
 * ErensiOS - WiFiScanner.h
 * Pasif Wi-Fi tarama, kanal analizi ve AP durum izleme modülü.
 *
 * Tasarım notları (performans):
 *  - WiFi.scanNetworks(async=true) kullanılır; tarama tamamlanana kadar
 *    loop() ya da web sunucusu ASLA bloklanmaz.
 *  - Sonuçlar sabit boyutlu bir dizide tutulur (heap parçalanmasını önlemek
 *    için dinamik String yerine char[] kullanılır).
 *  - delay() kullanılmaz; durum bir state machine ile ilerletilir.
 *
 * v0.1.0
 */

#ifndef ERENSIOS_WIFISCANNER_H
#define ERENSIOS_WIFISCANNER_H

#include <Arduino.h>
#include <WiFi.h>

#define WIFI_SCAN_MAX_RESULTS 40
#define WIFI_SSID_MAXLEN      33   // 32 + null
#define WIFI_ENC_MAXLEN       12

struct WifiNetworkInfo {
  char    ssid[WIFI_SSID_MAXLEN];
  char    bssid[18];     // "AA:BB:CC:DD:EE:FF\0"
  int8_t  rssi;
  uint8_t channel;
  char    enc[WIFI_ENC_MAXLEN];
};

enum class WifiScanState : uint8_t {
  IDLE = 0,
  RUNNING = 1,
  DONE = 2
};

class WiFiScannerClass {
public:
  void begin();

  // Taramayı başlatır (async, non-blocking). Zaten çalışıyorsa yok sayılır.
  void startScan();

  // Taramayı durdurmaya çalışır (devam eden donanım taramasını iptal eder,
  // sonraki loop() çağrısında sonuç toplanmaz).
  void stopScan();

  // loop() içinden sürekli çağrılmalı. Tarama bittiyse sonuçları toplar.
  // Bloklamaz; sadece WiFi.scanComplete() durumunu kontrol eder.
  void handle();

  bool isScanning() const { return _state == WifiScanState::RUNNING; }

  int  resultCount() const { return _count; }
  const WifiNetworkInfo& result(int i) const { return _results[i]; }

  // Kanal analizi: 1..13 arası her kanalda kaç ağ var.
  void channelHistogram(uint8_t out[14]) const;

  // Kendi erişim noktasının bilgisi
  const char* apSsid() const { return _apSsid; }
  uint8_t     apChannel() const { return _apChannel; }
  int         apClientCount() const;
  IPAddress   apIp() const { return WiFi.softAPIP(); }
  String      apMac() const { return WiFi.softAPmacAddress(); }

  void setApInfo(const char* ssid, uint8_t channel);

private:
  WifiScanState   _state = WifiScanState::IDLE;
  WifiNetworkInfo _results[WIFI_SCAN_MAX_RESULTS];
  int             _count = 0;
  bool            _cancelled = false;

  char    _apSsid[WIFI_SSID_MAXLEN] = {0};
  uint8_t _apChannel = 1;

  static const char* encTypeToStr(wifi_auth_mode_t mode);
};

extern WiFiScannerClass WiFiScanner;

#endif // ERENSIOS_WIFISCANNER_H
