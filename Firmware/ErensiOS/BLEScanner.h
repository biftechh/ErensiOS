/*
 * ErensiOS - BLEScanner.h
 * Pasif BLE tarama + Bluetooth Classic keşif modülü.
 *
 * Tasarım notları (performans):
 *  - Yalnızca ESP32 Arduino çekirdeğiyle birlikte GELEN kütüphaneler
 *    kullanılır (BLEDevice.h, BluetoothSerial.h). Harici kütüphane
 *    kurulumu GEREKMEZ.
 *  - BLE taraması ayrı bir FreeRTOS görevinde (Core 0) çalışır, böylece
 *    web sunucusunu (Core 1, loop()) ASLA bloklamaz.
 *  - Sonuçlara erişim bir mutex (SemaphoreHandle_t) ile korunur.
 *  - Sabit boyutlu dizi kullanılır; dinamik heap parçalanması önlenir.
 *
 * v0.1.0
 */

#ifndef ERENSIOS_BLESCANNER_H
#define ERENSIOS_BLESCANNER_H

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>
#include <BluetoothSerial.h>

#define BLE_SCAN_MAX_RESULTS 30
#define BTC_SCAN_MAX_RESULTS 20
#define BT_NAME_MAXLEN       32

struct BleDeviceInfo {
  char   name[BT_NAME_MAXLEN];
  char   mac[18];
  int8_t rssi;
  char   advType[16]; // "ADV_IND", "SCAN_RSP" vb. kisaltilmis
};

struct BtClassicDeviceInfo {
  char   name[BT_NAME_MAXLEN];
  char   mac[18];
  int8_t rssi;
};

class BLEScannerClass {
public:
  void begin();

  // --- BLE (pasif) ---
  void startBleScan();
  void stopBleScan();
  bool isBleScanning() const { return _bleScanning; }

  // Sonuclari güvenli şekilde kopyalar (mutex ile). Web handler bunu çağırır.
  int copyBleResults(BleDeviceInfo* outArr, int maxOut);

  // --- Bluetooth Classic ---
  void startClassicDiscovery();
  int  copyClassicResults(BtClassicDeviceInfo* outArr, int maxOut);
  bool isClassicDiscovering() const { return _btcDiscovering; }

  // loop() içinden çağrılır; sadece hafif durum kontrolleri yapar (bloklamaz).
  void handle();

private:
  static void bleTaskFunc(void* param);
  static void onClassicDeviceFound(BTAdvertisedDevice* pDevice);

  void addOrUpdateBleDevice(const char* name, const char* mac, int8_t rssi, const char* advType);

  TaskHandle_t _bleTaskHandle = nullptr;
  SemaphoreHandle_t _mutex = nullptr;

  BleDeviceInfo _bleResults[BLE_SCAN_MAX_RESULTS];
  int _bleCount = 0;
  volatile bool _bleScanning = false;
  volatile bool _bleStopRequested = false;

  static BtClassicDeviceInfo _btcResults[BTC_SCAN_MAX_RESULTS];
  static int _btcCount;
  volatile bool _btcDiscovering = false;
  unsigned long _btcStartedAt = 0;

  BluetoothSerial _btClassic;
  bool _btClassicStarted = false;

  class AdvCallback : public BLEAdvertisedDeviceCallbacks {
  public:
    explicit AdvCallback(BLEScannerClass* owner) : _owner(owner) {}
    void onResult(BLEAdvertisedDevice advertisedDevice) override;
  private:
    BLEScannerClass* _owner;
  };

  AdvCallback* _advCallback = nullptr;
};

extern BLEScannerClass BLEScanner;

#endif // ERENSIOS_BLESCANNER_H
