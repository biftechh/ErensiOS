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
