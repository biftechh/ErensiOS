/*
 * ErensiOS - BLEScanner.cpp
 * v0.1.0
 */

#include "BLEScanner.h"

BLEScannerClass BLEScanner;

BtClassicDeviceInfo BLEScannerClass::_btcResults[BTC_SCAN_MAX_RESULTS];
int BLEScannerClass::_btcCount = 0;

static BLEScan* g_pBleScan = nullptr;

void BLEScannerClass::begin() {
  _mutex = xSemaphoreCreateMutex();
  _bleCount = 0;
  _btcCount = 0;

  BLEDevice::init("ErensiOS");
  g_pBleScan = BLEDevice::getScan();
  _advCallback = new AdvCallback(this);
  g_pBleScan->setAdvertisedDeviceCallbacks(_advCallback, /*wantDuplicates=*/true);
  g_pBleScan->setActiveScan(false); // PASIF tarama (scan request gondermez)
  g_pBleScan->setInterval(100);
  g_pBleScan->setWindow(90);
}

// ---------------- BLE ----------------

void BLEScannerClass::AdvCallback::onResult(BLEAdvertisedDevice advertisedDevice) {
  const char* name = advertisedDevice.haveName() ? advertisedDevice.getName().c_str() : "";
  String macStr = advertisedDevice.getAddress().toString().c_str();
  int8_t rssi = (int8_t)advertisedDevice.getRSSI();

  // Reklam paketinin tasidigi bilgiye gore kisa bir etiket (analiz amacli).
  const char* advType = advertisedDevice.haveServiceUUID() ? "SERVICE" : "ADV";

  _owner->addOrUpdateBleDevice(name, macStr.c_str(), rssi, advType);
}

void BLEScannerClass::addOrUpdateBleDevice(const char* name, const char* mac, int8_t rssi, const char* advType) {
  if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(50)) != pdTRUE) {
    return; // mesgul, bu olcumu atla (veri kaybi onemli degil, bir sonrakinde gelir)
  }

  // Zaten listede var mi (MAC'e gore)?
  for (int i = 0; i < _bleCount; i++) {
    if (strcmp(_bleResults[i].mac, mac) == 0) {
      _bleResults[i].rssi = rssi;
      if (strlen(name) > 0) {
        strncpy(_bleResults[i].name, name, BT_NAME_MAXLEN - 1);
        _bleResults[i].name[BT_NAME_MAXLEN - 1] = '\0';
      }
      xSemaphoreGive(_mutex);
      return;
    }
  }

  // Yeni cihaz, yer varsa ekle
  if (_bleCount < BLE_SCAN_MAX_RESULTS) {
    BleDeviceInfo& d = _bleResults[_bleCount];
    strncpy(d.name, name, BT_NAME_MAXLEN - 1);
    d.name[BT_NAME_MAXLEN - 1] = '\0';
    strncpy(d.mac, mac, sizeof(d.mac) - 1);
    d.mac[sizeof(d.mac) - 1] = '\0';
    d.rssi = rssi;
    strncpy(d.advType, advType, sizeof(d.advType) - 1);
    d.advType[sizeof(d.advType) - 1] = '\0';
    _bleCount++;
  }

  xSemaphoreGive(_mutex);
}

void BLEScannerClass::bleTaskFunc(void* param) {
  BLEScannerClass* self = (BLEScannerClass*)param;

  while (!self->_bleStopRequested) {
    // Her dongude 3 saniyelik pasif tarama penceresi.
    // start() bu sureyi BLOKE EDER ama bu, ayri bir FreeRTOS gorevi
    // (Core 0) oldugu icin web sunucusunu (Core 1) ETKILEMEZ.
    g_pBleScan->start(3 /*saniye*/, nullptr, false);
    g_pBleScan->clearResults(); // dahili buffer temizle (RAM), bizim listemiz ayri
  }

  self->_bleScanning = false;
  self->_bleTaskHandle = nullptr;
  vTaskDelete(NULL);
}

void BLEScannerClass::startBleScan() {
  if (_bleScanning) return;

  if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
    _bleCount = 0;
    xSemaphoreGive(_mutex);
  }

  _bleStopRequested = false;
  _bleScanning = true;

  xTaskCreatePinnedToCore(
    bleTaskFunc,
    "ErensiBleScan",
    4096,     // stack boyutu (bayt) - dusuk tutuldu
    this,
    1,        // oncelik
    &_bleTaskHandle,
    0         // Core 0 (web sunucusu Core 1'de calisir)
  );
}

void BLEScannerClass::stopBleScan() {
  if (!_bleScanning) return;
  _bleStopRequested = true;
  if (g_pBleScan) {
    g_pBleScan->stop(); // mevcut bekleyen start() cagrisini erken sonlandirir
  }
}

int BLEScannerClass::copyBleResults(BleDeviceInfo* outArr, int maxOut) {
  int n = 0;
  if (xSemaphoreTake(_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
    n = min(_bleCount, maxOut);
    memcpy(outArr, _bleResults, n * sizeof(BleDeviceInfo));
    xSemaphoreGive(_mutex);
  }
  return n;
}

// ---------------- Bluetooth Classic ----------------

void BLEScannerClass::onClassicDeviceFound(BTAdvertisedDevice* pDevice) {
  if (_btcCount >= BTC_SCAN_MAX_RESULTS) return;

  BtClassicDeviceInfo& d = _btcResults[_btcCount];

  String name = pDevice->getName();
  strncpy(d.name, name.c_str(), BT_NAME_MAXLEN - 1);
  d.name[BT_NAME_MAXLEN - 1] = '\0';

  String mac = pDevice->getAddress().toString();
  strncpy(d.mac, mac.c_str(), sizeof(d.mac) - 1);
  d.mac[sizeof(d.mac) - 1] = '\0';

  d.rssi = (int8_t)pDevice->getRSSI();

  _btcCount++;
}

void BLEScannerClass::startClassicDiscovery() {
  if (_btcDiscovering) return;

  if (!_btClassicStarted) {
    _btClassic.begin("ErensiOS-BTC", false);
    _btClassicStarted = true;
  }

  _btcCount = 0;
  _btcDiscovering = true;
  _btcStartedAt = millis();

  // discoverAsync NON-BLOCKING'tir; sonuclar callback ile arka planda gelir.
  _btClassic.discoverAsync([this](BTAdvertisedDevice* pDevice) {
    onClassicDeviceFound(pDevice);
  });
}

int BLEScannerClass::copyClassicResults(BtClassicDeviceInfo* outArr, int maxOut) {
  int n = min(_btcCount, maxOut);
  memcpy(outArr, _btcResults, n * sizeof(BtClassicDeviceInfo));
  return n;
}

void BLEScannerClass::handle() {
  // BT Classic kesif suresi doldu mu kontrol et (yaklasik 8 sn).
  if (_btcDiscovering && (millis() - _btcStartedAt > 8000)) {
    _btClassic.discoverAsyncStop();
    _btcDiscovering = false;
  }
}
