/*
 * ErensiOS - WiFiScanner.cpp
 * v0.1.0
 */

#include "WiFiScanner.h"
#include "esp_wifi.h"

WiFiScannerClass WiFiScanner;

void WiFiScannerClass::begin() {
  _state = WifiScanState::IDLE;
  _count = 0;
  _cancelled = false;
}

void WiFiScannerClass::setApInfo(const char* ssid, uint8_t channel) {
  strncpy(_apSsid, ssid, WIFI_SSID_MAXLEN - 1);
  _apSsid[WIFI_SSID_MAXLEN - 1] = '\0';
  _apChannel = channel;
}

int WiFiScannerClass::apClientCount() const {
  wifi_sta_list_t staList;
  if (esp_wifi_ap_get_sta_list(&staList) != ESP_OK) {
    return 0;
  }
  return staList.num;
}

void WiFiScannerClass::startScan() {
  if (_state == WifiScanState::RUNNING) {
    return; // zaten çalışıyor
  }
  _cancelled = false;
  _count = 0;
  // showHidden=true, passive=false(active probe degil varsayilan ama
  // pasif davranis icin kisa sure), channel=0 (tum kanallar)
  // STA arayuzu AP+STA modunda zaten acik; scanNetworks AP modunu etkilemez.
  int ret = WiFi.scanNetworks(/*async=*/true, /*show_hidden=*/true);
  if (ret == WIFI_SCAN_RUNNING || ret == WIFI_SCAN_FAILED || ret >= 0) {
    _state = WifiScanState::RUNNING;
  }
}

void WiFiScannerClass::stopScan() {
  if (_state == WifiScanState::RUNNING) {
    _cancelled = true;
    WiFi.scanDelete();
    _state = WifiScanState::IDLE;
  }
}

const char* WiFiScannerClass::encTypeToStr(wifi_auth_mode_t mode) {
  switch (mode) {
    case WIFI_AUTH_OPEN:            return "ACIK";
    case WIFI_AUTH_WEP:             return "WEP";
    case WIFI_AUTH_WPA_PSK:         return "WPA";
    case WIFI_AUTH_WPA2_PSK:        return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK:    return "WPA/WPA2";
    case WIFI_AUTH_WPA2_ENTERPRISE: return "WPA2-ENT";
    case WIFI_AUTH_WPA3_PSK:        return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK:   return "WPA2/3";
    default:                        return "BILINMIYOR";
  }
}

void WiFiScannerClass::handle() {
  if (_state != WifiScanState::RUNNING) {
    return;
  }

  int16_t n = WiFi.scanComplete();

  if (n == WIFI_SCAN_RUNNING) {
    return; // hala tarıyor, loop'u bloklamadan cik
  }

  if (_cancelled) {
    _state = WifiScanState::IDLE;
    return;
  }

  if (n == WIFI_SCAN_FAILED) {
    _state = WifiScanState::DONE;
    _count = 0;
    return;
  }

  // n >= 0 : tarama tamamlandi, sonuclari topla
  _count = min((int)n, WIFI_SCAN_MAX_RESULTS);
  for (int i = 0; i < _count; i++) {
    WifiNetworkInfo& info = _results[i];

    String ssid = WiFi.SSID(i);
    strncpy(info.ssid, ssid.c_str(), WIFI_SSID_MAXLEN - 1);
    info.ssid[WIFI_SSID_MAXLEN - 1] = '\0';

    String bssid = WiFi.BSSIDstr(i);
    strncpy(info.bssid, bssid.c_str(), sizeof(info.bssid) - 1);
    info.bssid[sizeof(info.bssid) - 1] = '\0';

    info.rssi = (int8_t)WiFi.RSSI(i);
    info.channel = (uint8_t)WiFi.channel(i);

    const char* enc = encTypeToStr(WiFi.encryptionType(i));
    strncpy(info.enc, enc, WIFI_ENC_MAXLEN - 1);
    info.enc[WIFI_ENC_MAXLEN - 1] = '\0';
  }

  WiFi.scanDelete(); // tarama bufferini serbest birak (RAM)
  _state = WifiScanState::DONE;
}

void WiFiScannerClass::channelHistogram(uint8_t out[14]) const {
  memset(out, 0, 14 * sizeof(uint8_t));
  for (int i = 0; i < _count; i++) {
    uint8_t ch = _results[i].channel;
    if (ch >= 1 && ch <= 13) {
      if (out[ch] < 255) out[ch]++;
    }
  }
}
