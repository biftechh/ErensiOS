/*
 * ErensiOS - WebContent.h
 * WebPanel dosyalarinin (index.html, style.css, app.js) PROGMEM olarak
 * flash'a gomulmus hali. Boylece SPIFFS/LittleFS yukleme adimina GEREK KALMAZ;
 * telefon + OTG ile TEK SEFERDE (sadece .ino derleyip yukleyerek) tam panel calisir.
 *
 * Bu dosya WebPanel/index.html, WebPanel/style.css, WebPanel/app.js dosyalarinin
 * birebir icerigini tasir. Panel dosyalarinda degisiklik yaparsaniz bu header'i
 * da guncellemeniz gerekir.
 *
 * v0.1.0
 */

#ifndef ERENSIOS_WEBCONTENT_H
#define ERENSIOS_WEBCONTENT_H

#include <Arduino.h>

static const char INDEX_HTML[] PROGMEM = R"ERENSIOS(
<!DOCTYPE html>
<html lang="tr">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
<title>ErensiOS</title>
<link rel="stylesheet" href="/style.css">
</head>
<body>

<header class="topbar">
  <div class="brand">
    <span class="dot" id="connDot"></span>
    <h1>ErensiOS</h1>
  </div>
  <span class="ver">v0.1.0</span>
</header>

<nav class="tabs">
  <button class="tab-btn active" data-view="view-status">Durum</button>
  <button class="tab-btn" data-view="view-wifi">Wi-Fi</button>
  <button class="tab-btn" data-view="view-ble">Bluetooth</button>
  <button class="tab-btn" data-view="view-system">Sistem</button>
</nav>

<main>

  <!-- DURUM -->
  <section id="view-status" class="view active">
    <div class="card">
      <h2>Erişim Noktası</h2>
      <div class="stat-grid">
        <div class="stat"><div class="label">SSID</div><div class="value" id="apSsid">-</div></div>
        <div class="stat"><div class="label">Kanal</div><div class="value" id="apChannel">-</div></div>
        <div class="stat"><div class="label">Bağlı İstemci</div><div class="value" id="apClients">0</div></div>
        <div class="stat"><div class="label">IP</div><div class="value" id="apIp">-</div></div>
      </div>
    </div>

    <div class="card">
      <h2>Sistem Durumu</h2>
      <div class="stat-grid">
        <div class="stat"><div class="label">Çalışma Süresi</div><div class="value" id="sUptime">-</div></div>
        <div class="stat"><div class="label">Boş RAM</div><div class="value" id="sHeap">-</div></div>
        <div class="stat"><div class="label">Wi-Fi Tarama</div><div class="value" id="sWifiState">Boşta</div></div>
        <div class="stat"><div class="label">BLE Tarama</div><div class="value" id="sBleState">Boşta</div></div>
      </div>
    </div>

    <div class="notice">
      Bu panel yalnızca kendi cihazlarınızda ve izin verilen test ortamlarında kullanım içindir.
    </div>
  </section>

  <!-- WIFI -->
  <section id="view-wifi" class="view">
    <div class="card">
      <h2>Wi-Fi Tarama</h2>
      <div class="row">
        <button class="btn primary" id="btnWifiStart">Taramayı Başlat</button>
        <button class="btn danger" id="btnWifiStop">Durdur</button>
      </div>
      <div class="list" id="wifiList">
        <div class="empty">Henüz tarama yapılmadı.</div>
      </div>
    </div>

    <div class="card">
      <h2>Kanal Analizi</h2>
      <div class="channel-bars" id="channelBars"></div>
    </div>
  </section>

  <!-- BLUETOOTH -->
  <section id="view-ble" class="view">
    <div class="card">
      <h2>BLE Tarama</h2>
      <div class="row">
        <button class="btn primary" id="btnBleStart">Taramayı Başlat</button>
        <button class="btn danger" id="btnBleStop">Durdur</button>
      </div>
      <div class="list" id="bleList">
        <div class="empty">Henüz tarama yapılmadı.</div>
      </div>
    </div>

    <div class="card">
      <h2>Bluetooth Classic</h2>
      <div class="row">
        <button class="btn primary" id="btnBtcStart">Cihaz Keşfet</button>
      </div>
      <div class="list" id="btcList">
        <div class="empty">Henüz keşif yapılmadı.</div>
      </div>
    </div>
  </section>

  <!-- SYSTEM -->
  <section id="view-system" class="view">
    <div class="card">
      <h2>Donanım Bilgisi</h2>
      <div class="stat-grid">
        <div class="stat"><div class="label">Chip</div><div class="value" id="hwChip">-</div></div>
        <div class="stat"><div class="label">Flash</div><div class="value" id="hwFlash">-</div></div>
        <div class="stat"><div class="label">CPU</div><div class="value" id="hwCpu">-</div></div>
        <div class="stat"><div class="label">SDK</div><div class="value" id="hwSdk">-</div></div>
      </div>
    </div>
    <div class="card">
      <h2>Wi-Fi Yapılandırması</h2>
      <div class="stat-grid">
        <div class="stat"><div class="label">Mod</div><div class="value">AP</div></div>
        <div class="stat"><div class="label">MAC</div><div class="value" id="hwMac">-</div></div>
      </div>
    </div>
  </section>

</main>

<footer class="foot">ErensiOS 0.1.0 · 192.168.4.1</footer>

<script src="/app.js"></script>
</body>
</html>

)ERENSIOS";

static const char STYLE_CSS[] PROGMEM = R"ERENSIOS(
/* ErensiOS WebPanel - style.css
   Koyu tema, yeşil vurgular, mobil uyumlu
   v0.1.0
*/

:root {
  --bg-0: #0a0e0c;
  --bg-1: #101613;
  --bg-2: #161d19;
  --border: #22302a;
  --green: #22c55e;
  --green-dim: #15803d;
  --green-glow: rgba(34, 197, 94, 0.25);
  --text-0: #e7f5ec;
  --text-1: #9fb3a8;
  --text-2: #5d6d65;
  --danger: #ef4444;
  --warn: #eab308;
  --radius: 10px;
}

* {
  box-sizing: border-box;
  margin: 0;
  padding: 0;
}

html, body {
  background: var(--bg-0);
  color: var(--text-0);
  font-family: -apple-system, "Segoe UI", Roboto, "Helvetica Neue", Arial, sans-serif;
  font-size: 15px;
  -webkit-tap-highlight-color: transparent;
}

body {
  min-height: 100vh;
  display: flex;
  flex-direction: column;
}

header.topbar {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 14px 16px;
  background: var(--bg-1);
  border-bottom: 1px solid var(--border);
  position: sticky;
  top: 0;
  z-index: 10;
}

header.topbar .brand {
  display: flex;
  align-items: center;
  gap: 10px;
}

header.topbar .brand .dot {
  width: 10px;
  height: 10px;
  border-radius: 50%;
  background: var(--green);
  box-shadow: 0 0 8px var(--green-glow);
}

header.topbar h1 {
  font-size: 17px;
  font-weight: 600;
  letter-spacing: 0.3px;
}

header.topbar .ver {
  font-size: 11px;
  color: var(--text-2);
}

nav.tabs {
  display: flex;
  background: var(--bg-1);
  border-bottom: 1px solid var(--border);
  overflow-x: auto;
  position: sticky;
  top: 53px;
  z-index: 9;
}

nav.tabs button {
  flex: 1 0 auto;
  min-width: 90px;
  background: transparent;
  border: none;
  color: var(--text-1);
  padding: 12px 10px;
  font-size: 13px;
  font-weight: 500;
  border-bottom: 2px solid transparent;
}

nav.tabs button.active {
  color: var(--green);
  border-bottom: 2px solid var(--green);
}

main {
  flex: 1;
  padding: 14px;
  max-width: 720px;
  width: 100%;
  margin: 0 auto;
}

.view { display: none; }
.view.active { display: block; }

.card {
  background: var(--bg-1);
  border: 1px solid var(--border);
  border-radius: var(--radius);
  padding: 14px;
  margin-bottom: 12px;
}

.card h2 {
  font-size: 14px;
  color: var(--text-1);
  font-weight: 600;
  text-transform: uppercase;
  letter-spacing: 0.6px;
  margin-bottom: 10px;
}

.stat-grid {
  display: grid;
  grid-template-columns: repeat(2, 1fr);
  gap: 10px;
}

.stat {
  background: var(--bg-2);
  border: 1px solid var(--border);
  border-radius: var(--radius);
  padding: 10px 12px;
}

.stat .label {
  font-size: 11px;
  color: var(--text-2);
  text-transform: uppercase;
  letter-spacing: 0.5px;
}

.stat .value {
  font-size: 19px;
  font-weight: 700;
  color: var(--green);
  margin-top: 2px;
}

.row {
  display: flex;
  gap: 10px;
  margin-top: 4px;
}

button.btn {
  flex: 1;
  background: var(--bg-2);
  color: var(--text-0);
  border: 1px solid var(--border);
  border-radius: var(--radius);
  padding: 11px 14px;
  font-size: 14px;
  font-weight: 600;
}

button.btn.primary {
  background: var(--green-dim);
  border-color: var(--green);
  color: #eafff1;
}

button.btn.danger {
  border-color: var(--danger);
  color: var(--danger);
}

button.btn:active { opacity: 0.75; }
button.btn:disabled { opacity: 0.4; }

.list {
  display: flex;
  flex-direction: column;
  gap: 8px;
  margin-top: 10px;
}

.item {
  background: var(--bg-2);
  border: 1px solid var(--border);
  border-radius: var(--radius);
  padding: 10px 12px;
  display: flex;
  justify-content: space-between;
  align-items: center;
  gap: 8px;
}

.item .meta { min-width: 0; }

.item .name {
  font-weight: 600;
  font-size: 14px;
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
}

.item .sub {
  font-size: 11.5px;
  color: var(--text-2);
  margin-top: 2px;
}

.rssi {
  font-size: 13px;
  font-weight: 700;
  padding: 3px 8px;
  border-radius: 20px;
  white-space: nowrap;
}

.rssi.good { color: var(--green); background: rgba(34,197,94,0.12); }
.rssi.mid  { color: var(--warn);  background: rgba(234,179,8,0.12); }
.rssi.weak { color: var(--text-2); background: rgba(93,109,101,0.12); }

.empty {
  text-align: center;
  color: var(--text-2);
  padding: 20px 0;
  font-size: 13px;
}

.badge {
  display: inline-block;
  font-size: 10.5px;
  padding: 2px 7px;
  border-radius: 20px;
  border: 1px solid var(--border);
  color: var(--text-1);
  margin-left: 6px;
}

.channel-bars {
  display: grid;
  grid-template-columns: repeat(13, 1fr);
  gap: 3px;
  align-items: end;
  height: 90px;
  margin-top: 8px;
}

.channel-bars .bar {
  background: var(--green-dim);
  border-radius: 3px 3px 0 0;
  position: relative;
  min-height: 2px;
}

.channel-bars .bar span {
  position: absolute;
  bottom: -16px;
  left: 0;
  right: 0;
  text-align: center;
  font-size: 9px;
  color: var(--text-2);
}

footer.foot {
  text-align: center;
  color: var(--text-2);
  font-size: 11px;
  padding: 16px 0 24px;
}

.spinner {
  display: inline-block;
  width: 13px;
  height: 13px;
  border: 2px solid var(--border);
  border-top-color: var(--green);
  border-radius: 50%;
  animation: spin 0.7s linear infinite;
  vertical-align: middle;
  margin-right: 6px;
}

@keyframes spin { to { transform: rotate(360deg); } }

.notice {
  font-size: 12px;
  color: var(--text-1);
  background: var(--bg-2);
  border-left: 3px solid var(--green);
  padding: 8px 10px;
  border-radius: 6px;
  margin-bottom: 10px;
}

)ERENSIOS";

static const char APP_JS[] PROGMEM = R"ERENSIOS(
/* ErensiOS WebPanel - app.js
   Tüm istekler kısa aralıklı polling ile yapılır (websocket yok, bellek dostu).
   v0.1.0
*/

(function () {
  "use strict";

  const $ = (id) => document.getElementById(id);

  // ---- Tab switching ----
  document.querySelectorAll(".tab-btn").forEach((btn) => {
    btn.addEventListener("click", () => {
      document.querySelectorAll(".tab-btn").forEach((b) => b.classList.remove("active"));
      document.querySelectorAll(".view").forEach((v) => v.classList.remove("active"));
      btn.classList.add("active");
      $(btn.dataset.view).classList.add("active");
    });
  });

  function rssiClass(rssi) {
    if (rssi >= -60) return "good";
    if (rssi >= -75) return "mid";
    return "weak";
  }

  function fmtUptime(sec) {
    const d = Math.floor(sec / 86400);
    const h = Math.floor((sec % 86400) / 3600);
    const m = Math.floor((sec % 3600) / 60);
    const s = Math.floor(sec % 60);
    if (d > 0) return `${d}g ${h}s ${m}d`;
    if (h > 0) return `${h}s ${m}d`;
    return `${m}d ${s}sn`;
  }

  function fmtBytes(b) {
    if (b > 1024 * 1024) return (b / (1024 * 1024)).toFixed(2) + " MB";
    if (b > 1024) return (b / 1024).toFixed(1) + " KB";
    return b + " B";
  }

  // ---- STATUS POLL ----
  async function pollStatus() {
    try {
      const r = await fetch("/api/status");
      if (!r.ok) throw new Error("status http " + r.status);
      const d = await r.json();

      $("connDot").style.background = "#22c55e";

      $("apSsid").textContent = d.ap_ssid;
      $("apChannel").textContent = d.ap_channel;
      $("apClients").textContent = d.ap_clients;
      $("apIp").textContent = d.ap_ip;

      $("sUptime").textContent = fmtUptime(d.uptime_s);
      $("sHeap").textContent = fmtBytes(d.free_heap);
      $("sWifiState").textContent = d.wifi_scanning ? "Taranıyor..." : "Boşta";
      $("sBleState").textContent = d.ble_scanning ? "Taranıyor..." : "Boşta";

      $("hwChip").textContent = d.chip_model;
      $("hwFlash").textContent = d.flash_mb + " MB";
      $("hwCpu").textContent = d.cpu_mhz + " MHz";
      $("hwSdk").textContent = d.sdk_version;
      $("hwMac").textContent = d.ap_mac;
    } catch (e) {
      $("connDot").style.background = "#ef4444";
    }
  }

  // ---- WIFI ----
  function renderWifiList(list) {
    const el = $("wifiList");
    if (!list || list.length === 0) {
      el.innerHTML = '<div class="empty">Ağ bulunamadı.</div>';
      return;
    }
    el.innerHTML = list
      .map(
        (n) => `
      <div class="item">
        <div class="meta">
          <div class="name">${escapeHtml(n.ssid || "(gizli)")}</div>
          <div class="sub">${n.bssid} · CH ${n.channel} · ${n.enc}</div>
        </div>
        <div class="rssi ${rssiClass(n.rssi)}">${n.rssi} dBm</div>
      </div>`
      )
      .join("");
  }

  function renderChannelBars(list) {
    const counts = new Array(14).fill(0); // 1..13
    (list || []).forEach((n) => {
      if (n.channel >= 1 && n.channel <= 13) counts[n.channel]++;
    });
    const max = Math.max(1, ...counts);
    const el = $("channelBars");
    el.innerHTML = "";
    for (let ch = 1; ch <= 13; ch++) {
      const h = Math.round((counts[ch] / max) * 70) + 4;
      const bar = document.createElement("div");
      bar.className = "bar";
      bar.style.height = h + "px";
      bar.innerHTML = `<span>${ch}</span>`;
      bar.title = `Kanal ${ch}: ${counts[ch]} ağ`;
      el.appendChild(bar);
    }
  }

  async function wifiStart() {
    await fetch("/api/wifi/scan/start", { method: "POST" });
    pollWifiResults();
  }
  async function wifiStop() {
    await fetch("/api/wifi/scan/stop", { method: "POST" });
  }
  async function pollWifiResults() {
    try {
      const r = await fetch("/api/wifi/scan/results");
      const d = await r.json();
      renderWifiList(d.networks);
      renderChannelBars(d.networks);
    } catch (e) {
      /* sessizce geç */
    }
  }

  $("btnWifiStart").addEventListener("click", wifiStart);
  $("btnWifiStop").addEventListener("click", wifiStop);

  // ---- BLE ----
  function renderBleList(list) {
    const el = $("bleList");
    if (!list || list.length === 0) {
      el.innerHTML = '<div class="empty">Cihaz bulunamadı.</div>';
      return;
    }
    el.innerHTML = list
      .map(
        (d) => `
      <div class="item">
        <div class="meta">
          <div class="name">${escapeHtml(d.name || "(isimsiz)")}</div>
          <div class="sub">${d.mac} · ${d.adv_type}</div>
        </div>
        <div class="rssi ${rssiClass(d.rssi)}">${d.rssi} dBm</div>
      </div>`
      )
      .join("");
  }

  function renderBtcList(list) {
    const el = $("btcList");
    if (!list || list.length === 0) {
      el.innerHTML = '<div class="empty">Cihaz bulunamadı.</div>';
      return;
    }
    el.innerHTML = list
      .map(
        (d) => `
      <div class="item">
        <div class="meta">
          <div class="name">${escapeHtml(d.name || "(isimsiz)")}</div>
          <div class="sub">${d.mac}</div>
        </div>
        <div class="rssi ${rssiClass(d.rssi)}">${d.rssi} dBm</div>
      </div>`
      )
      .join("");
  }

  async function bleStart() {
    await fetch("/api/ble/scan/start", { method: "POST" });
    pollBleResults();
  }
  async function bleStop() {
    await fetch("/api/ble/scan/stop", { method: "POST" });
  }
  async function pollBleResults() {
    try {
      const r = await fetch("/api/ble/scan/results");
      const d = await r.json();
      renderBleList(d.devices);
    } catch (e) {}
  }

  async function btcStart() {
    $("btcList").innerHTML = '<div class="empty"><span class="spinner"></span>Keşfediliyor (8 sn)...</div>';
    await fetch("/api/btc/discover/start", { method: "POST" });
    setTimeout(pollBtcResults, 9000);
  }
  async function pollBtcResults() {
    try {
      const r = await fetch("/api/btc/discover/results");
      const d = await r.json();
      renderBtcList(d.devices);
    } catch (e) {}
  }

  $("btnBleStart").addEventListener("click", bleStart);
  $("btnBleStop").addEventListener("click", bleStop);
  $("btnBtcStart").addEventListener("click", btcStart);

  function escapeHtml(s) {
    return String(s).replace(/[&<>"']/g, (c) => ({
      "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;"
    }[c]));
  }

  // ---- Periodic polling (bellek dostu: sabit, kısa aralıklı) ----
  pollStatus();
  setInterval(pollStatus, 2000);

  setInterval(() => {
    if (document.getElementById("view-wifi").classList.contains("active")) {
      pollWifiResults();
    }
    if (document.getElementById("view-ble").classList.contains("active")) {
      pollBleResults();
    }
  }, 3000);
})();

)ERENSIOS";

#endif // ERENSIOS_WEBCONTENT_H
