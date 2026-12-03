#pragma once
#include <Arduino.h>

// ARQUIVO GERADO AUTOMATICAMENTE a partir de data/index.html por
// tools/embed_html.py - NAO EDITE AQUI, edite data/index.html.
// Cópia de reserva da página na Flash (PROGMEM), usada quando o SPIFFS
// não tem o index.html (ex.: 'uploadfs' não foi executado).
const char INDEX_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="pt-BR">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <title>Bafômetro EletronJun</title>
  <link rel="icon" href="data:image/svg+xml,<svg xmlns=%22http://www.w3.org/2000/svg%22 viewBox=%220 0 100 100%22><text y=%22.9em%22 font-size=%2290%22>🫁</text></svg>">
  <style>
    :root {
      --bg: #0b0f19;
      --card-bg: #151d30;
      --card-border: #1e2942;
      --text: #f1f5f9;
      --text-muted: #94a3b8;
      --primary: #10b981;
      --primary-hover: #059669;
      --primary-light: rgba(16, 185, 129, 0.15);
      --amber: #f59e0b;
      --amber-light: rgba(245, 158, 11, 0.15);
      --rose: #ef4444;
      --rose-light: rgba(239, 68, 68, 0.15);
      --blue: #3b82f6;
      --blue-light: rgba(59, 130, 246, 0.15);
      --cyan: #06b6d4;
    }

    * { box-sizing: border-box; margin: 0; padding: 0; }

    body {
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Helvetica, Arial, sans-serif;
      background-color: var(--bg);
      color: var(--text);
      line-height: 1.5;
      padding: 16px 12px 60px;
      max-width: 460px;
      margin: 0 auto;
      -webkit-font-smoothing: antialiased;
    }

    /* Header */
    .header {
      text-align: center;
      margin-bottom: 16px;
      padding-top: 8px;
    }
    .brand-tag {
      display: inline-flex;
      align-items: center;
      gap: 6px;
      font-size: 11px;
      font-weight: 700;
      letter-spacing: 1.5px;
      text-transform: uppercase;
      color: var(--primary);
      background: var(--primary-light);
      padding: 4px 10px;
      border-radius: 999px;
      margin-bottom: 8px;
    }
    .brand-tag span { font-size: 14px; }
    h1 {
      font-size: 22px;
      font-weight: 800;
      letter-spacing: -0.5px;
      margin-bottom: 4px;
    }
    .subtitle {
      font-size: 13px;
      color: var(--text-muted);
    }

    /* Status Bar */
    .top-bar {
      display: flex;
      justify-content: space-between;
      align-items: center;
      background: var(--card-bg);
      border: 1px solid var(--card-border);
      border-radius: 12px;
      padding: 8px 14px;
      margin-bottom: 14px;
      font-size: 12px;
    }
    .conn-status {
      display: flex;
      align-items: center;
      gap: 6px;
      font-weight: 500;
    }
    .dot {
      width: 8px;
      height: 8px;
      border-radius: 50%;
      background: var(--primary);
      box-shadow: 0 0 8px var(--primary);
      transition: background 0.3s, box-shadow 0.3s;
    }
    .dot.offline {
      background: var(--rose);
      box-shadow: 0 0 8px var(--rose);
    }
    .battery-info {
      display: flex;
      align-items: center;
      gap: 6px;
      color: var(--text-muted);
      font-weight: 600;
    }
    .battery-icon {
      width: 22px;
      height: 11px;
      border: 1.5px solid #64748b;
      border-radius: 3px;
      position: relative;
      padding: 1px;
      display: flex;
      align-items: center;
    }
    .battery-icon::after {
      content: '';
      position: absolute;
      right: -3.5px;
      top: 2px;
      width: 2px;
      height: 4px;
      background: #64748b;
      border-radius: 0 1px 1px 0;
    }
    .battery-fill {
      height: 100%;
      background: var(--primary);
      border-radius: 1px;
      transition: width 0.4s ease, background 0.4s ease;
      width: 100%;
    }

    /* Cards */
    .card {
      background: var(--card-bg);
      border: 1px solid var(--card-border);
      border-radius: 16px;
      padding: 20px;
      margin-bottom: 14px;
      box-shadow: 0 4px 20px rgba(0,0,0,0.25);
    }

    /* State Header Badge */
    .badge-row {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 16px;
    }
    .badge {
      display: inline-flex;
      align-items: center;
      gap: 6px;
      padding: 5px 12px;
      border-radius: 20px;
      font-size: 12px;
      font-weight: 700;
      letter-spacing: 0.3px;
      text-transform: uppercase;
    }
    .badge-warmup { background: var(--amber-light); color: var(--amber); }
    .badge-ready  { background: var(--primary-light); color: var(--primary); }
    .badge-testing{ background: var(--rose-light); color: var(--rose); }
    .badge-result { background: var(--blue-light); color: var(--blue); }

    /* Animated Big Numbers */
    .big-timer {
      font-size: 54px;
      font-weight: 900;
      text-align: center;
      letter-spacing: -2px;
      margin: 10px 0 4px;
      line-height: 1;
    }
    .timer-label {
      text-align: center;
      font-size: 13px;
      color: var(--text-muted);
      margin-bottom: 16px;
    }

    /* Progress bar */
    .progress-track {
      background: #1e293b;
      border-radius: 999px;
      height: 10px;
      overflow: hidden;
      margin-bottom: 14px;
    }
    .progress-fill {
      height: 100%;
      background: linear-gradient(90deg, #10b981, #06b6d4);
      border-radius: 999px;
      transition: width 0.3s ease;
    }
    .progress-fill.testing {
      background: linear-gradient(90deg, #f59e0b, #ef4444);
    }

    /* Info callout */
    .callout {
      background: rgba(255, 255, 255, 0.03);
      border-left: 3px solid #334155;
      padding: 10px 14px;
      border-radius: 0 8px 8px 0;
      font-size: 12px;
      color: var(--text-muted);
      line-height: 1.4;
    }

    /* Form Controls */
    .input-group {
      margin-bottom: 14px;
    }
    .input-label {
      display: block;
      font-size: 12px;
      font-weight: 600;
      color: var(--text-muted);
      margin-bottom: 6px;
      text-transform: uppercase;
      letter-spacing: 0.5px;
    }
    input[type=text], input[type=number] {
      width: 100%;
      padding: 14px 16px;
      border-radius: 12px;
      border: 1.5px solid #2d3748;
      background: #0d1322;
      color: var(--text);
      font-size: 16px;
      outline: none;
      transition: border-color 0.2s, box-shadow 0.2s;
    }
    input[type=text]:focus, input[type=number]:focus {
      border-color: var(--primary);
      box-shadow: 0 0 0 3px rgba(16, 185, 129, 0.2);
    }
    input[type=text]::placeholder {
      color: #475569;
    }

    /* Buttons */
    .btn {
      width: 100%;
      padding: 15px;
      border-radius: 12px;
      border: none;
      font-size: 16px;
      font-weight: 700;
      cursor: pointer;
      display: flex;
      align-items: center;
      justify-content: center;
      gap: 8px;
      transition: transform 0.1s ease, filter 0.2s ease, background-color 0.2s ease;
    }
    .btn:active {
      transform: scale(0.98);
    }
    .btn-primary {
      background: linear-gradient(135deg, #10b981, #059669);
      color: #ffffff;
      box-shadow: 0 4px 14px rgba(16, 185, 129, 0.35);
    }
    .btn-primary:disabled {
      background: #1e293b;
      color: #64748b;
      cursor: not-allowed;
      box-shadow: none;
      transform: none;
    }
    .btn-secondary {
      background: #1e293b;
      color: var(--text);
      font-size: 13px;
      padding: 10px 14px;
      border-radius: 10px;
      font-weight: 600;
      margin-top: 10px;
    }
    .btn-secondary:hover {
      background: #283548;
    }

    /* Blow Animation */
    .blow-container {
      text-align: center;
      padding: 10px 0;
    }
    .blow-icon {
      font-size: 50px;
      display: inline-block;
      animation: pulseBlow 1.2s infinite ease-in-out;
    }
    @keyframes pulseBlow {
      0%, 100% { transform: scale(1); filter: drop-shadow(0 0 4px rgba(245,158,11,0.4)); }
      50% { transform: scale(1.18); filter: drop-shadow(0 0 16px rgba(239,68,68,0.8)); }
    }

    /* Result styling */
    .result-card {
      text-align: center;
      padding: 8px 0 12px;
    }
    .result-name {
      font-size: 14px;
      color: var(--text-muted);
      margin-bottom: 6px;
    }
    .result-name b {
      color: var(--text);
      font-size: 16px;
    }
    .result-badge-big {
      display: inline-block;
      font-size: 32px;
      font-weight: 900;
      letter-spacing: 0.5px;
      padding: 10px 24px;
      border-radius: 16px;
      margin: 10px 0 14px;
      text-transform: uppercase;
    }
    .res-sobrio {
      background: var(--primary-light);
      color: #34d399;
      border: 1px solid rgba(52, 211, 153, 0.3);
    }
    .res-atencao {
      background: var(--amber-light);
      color: #fbbf24;
      border: 1px solid rgba(251, 191, 36, 0.3);
    }
    .res-alterado {
      background: var(--rose-light);
      color: #f87171;
      border: 1px solid rgba(248, 113, 113, 0.3);
    }

    .level-meter-label {
      display: flex;
      justify-content: space-between;
      font-size: 12px;
      color: var(--text-muted);
      margin-bottom: 4px;
    }
    .meter-track {
      height: 12px;
      background: #1e293b;
      border-radius: 999px;
      overflow: hidden;
      position: relative;
      margin-bottom: 12px;
    }
    .meter-fill {
      height: 100%;
      background: linear-gradient(90deg, #10b981 0%, #f59e0b 50%, #ef4444 100%);
      border-radius: 999px;
      transition: width 0.5s ease;
    }

    /* History table */
    .table-container {
      max-height: 280px;
      overflow-y: auto;
      margin: 10px 0;
      border-radius: 10px;
      background: #0d1322;
      border: 1px solid #1e293b;
    }
    table {
      width: 100%;
      border-collapse: collapse;
      font-size: 13px;
    }
    th, td {
      padding: 10px 12px;
      text-align: left;
      border-bottom: 1px solid #1e293b;
    }
    th {
      background: #151d30;
      color: var(--text-muted);
      font-weight: 600;
      font-size: 11px;
      text-transform: uppercase;
      letter-spacing: 0.5px;
      position: sticky;
      top: 0;
    }
    tr:last-child td { border-bottom: none; }
    .cat-tag {
      display: inline-block;
      padding: 2px 8px;
      border-radius: 6px;
      font-size: 11px;
      font-weight: 700;
    }
    .cat-Sobrio   { background: var(--primary-light); color: #34d399; }
    .cat-Atencao  { background: var(--amber-light);   color: #fbbf24; }
    .cat-Alterado { background: var(--rose-light);    color: #f87171; }

    .search-box {
      width: 100%;
      padding: 10px 14px;
      border-radius: 10px;
      border: 1px solid #2d3748;
      background: #0d1322;
      color: var(--text);
      font-size: 13px;
      margin-bottom: 10px;
    }
    .empty-state {
      text-align: center;
      padding: 28px 16px;
      color: #64748b;
      font-size: 13px;
    }

    .btn-row {
      display: flex;
      gap: 8px;
      margin-top: 10px;
    }
    .btn-row .btn { margin-top: 0; }

    /* Placar de líderes */
    .podium {
      display: grid;
      grid-template-columns: 1fr 1.15fr 1fr;
      align-items: end;
      gap: 8px;
      margin: 6px 0 12px;
    }
    .podium-slot { text-align: center; min-width: 0; }
    .podium-medal { font-size: 26px; line-height: 1; margin-bottom: 4px; }
    .podium-name {
      font-weight: 700;
      font-size: 13px;
      white-space: nowrap;
      overflow: hidden;
      text-overflow: ellipsis;
    }
    .podium-level { font-size: 12px; color: var(--text-muted); margin-bottom: 6px; }
    .podium-bar {
      border-radius: 10px 10px 4px 4px;
      display: flex;
      align-items: flex-start;
      justify-content: center;
      padding-top: 6px;
      font-weight: 800;
      font-size: 18px;
    }
    .podium-1 .podium-bar { height: 86px; background: rgba(250, 204, 21, 0.18); color: #facc15; border: 1px solid rgba(250, 204, 21, 0.35); }
    .podium-2 .podium-bar { height: 62px; background: rgba(203, 213, 225, 0.12); color: #cbd5e1; border: 1px solid rgba(203, 213, 225, 0.25); }
    .podium-3 .podium-bar { height: 46px; background: rgba(217, 119, 6, 0.15); color: #f59e0b; border: 1px solid rgba(217, 119, 6, 0.3); }
    .podium-1 .podium-name { font-size: 15px; }
    .podium-empty { opacity: 0.35; }
    .rank-list { list-style: none; }
    .rank-item {
      display: flex;
      align-items: center;
      gap: 10px;
      padding: 8px 4px;
      border-bottom: 1px solid #1e293b;
      font-size: 13px;
    }
    .rank-item:last-child { border-bottom: none; }
    .rank-pos { width: 26px; color: var(--text-muted); font-weight: 700; text-align: right; }
    .rank-name { flex: 1; min-width: 0; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; font-weight: 600; }
    .rank-tests { font-size: 11px; color: #64748b; }
    .rank-level { font-weight: 800; width: 44px; text-align: right; }
    .rank-note { font-size: 11px; color: #64748b; text-align: center; margin-top: 8px; }
  </style>
</head>
<body>

  <div class="header">
    <div class="brand-tag"><span>⚡</span> EletronJun</div>
    <h1>Bafômetro Digital</h1>
    <div class="subtitle">Interface de Controle Wi-Fi ESP32</div>
  </div>

  <!-- Top bar com status e bateria -->
  <div class="top-bar">
    <div class="conn-status">
      <div id="connDot" class="dot"></div>
      <span id="connText">Conectado</span>
    </div>
    <div class="battery-info" id="batteryInfo" style="display:none;">
      <div class="battery-icon">
        <div id="batteryFill" class="battery-fill"></div>
      </div>
      <span id="batteryPercent">--%</span>
      <span id="batteryVolts" style="font-weight:400; opacity:0.8;">(-- V)</span>
    </div>
  </div>

  <!-- Card Principal de Status / Ação -->
  <div class="card">
    <div class="badge-row">
      <span id="stateBadge" class="badge badge-warmup">Carregando...</span>
      <span id="subBadge" style="font-size:11px; color:var(--text-muted);">ESP32 OK</span>
    </div>

    <!-- Bloco 1: AQUECENDO -->
    <div id="warmupBlock" style="display:none;">
      <div class="big-timer" id="warmupTimer">--s</div>
      <div class="timer-label">Aguardando pré-aquecimento do sensor MQ-3</div>
      <div class="progress-track">
        <div id="warmupProgress" class="progress-fill" style="width:0%;"></div>
      </div>
      <div class="callout">
        O sensor de gás MQ-3 necessita estabilizar sua temperatura interna para realizar medições químicas estáveis e precisas.
      </div>
    </div>

    <!-- Bloco 2: PRONTO PARA TESTAR -->
    <div id="readyBlock" style="display:none;">
      <div class="input-group">
        <label class="input-label" for="nameInput">Nome do Participante</label>
        <input type="text" id="nameInput" placeholder="Ex: Lucas, Maria..." maxlength="40" autocomplete="off">
      </div>
      <div class="input-group">
        <label class="input-label" for="durationInput">Tempo de medição (segundos)</label>
        <input type="number" id="durationInput" value="5" min="2" max="30" step="1" inputmode="numeric">
      </div>
      <button class="btn btn-primary" id="startBtn" onclick="startTest()">
        <span>🚀</span> Iniciar Teste
      </button>
      <div class="callout" style="margin-top:14px;">
        Ao clicar em iniciar, aproxime a boca a cerca de 3 a 5 cm do bocal e prepare-se para soprar continuamente durante o tempo de medição escolhido acima.
      </div>
    </div>

    <!-- Bloco 3: TESTANDO (SOPRO EM ANDAMENTO) -->
    <div id="testingBlock" style="display:none;">
      <div class="blow-container">
        <div class="blow-icon">🌬️</div>
        <div class="big-timer" id="testingTimer" style="color:var(--amber);">5s</div>
        <div class="timer-label" style="font-weight:700; color:#fbbf24; text-transform:uppercase; letter-spacing:0.5px;">
          Sopre firme e continuamente agora!
        </div>
      </div>
      <div class="progress-track">
        <div id="testingProgress" class="progress-fill testing" style="width:0%;"></div>
      </div>
      <div class="callout">
        Capturando amostras de gás em tempo real pelo conversor ADC. Mantenha o sopro constante até o fim da contagem.
      </div>
    </div>

    <!-- Bloco 4: RESULTADO -->
    <div id="resultBlock" style="display:none;">
      <div class="result-card">
        <div class="result-name">Participante: <b id="resName">-</b></div>
        <div id="resCategoryBadge" class="result-badge-big res-sobrio">SÓBRIO</div>
        
        <div class="level-meter-label">
          <span>Nível detectado</span>
          <b id="resLevelPct">0%</b>
        </div>
        <div class="meter-track">
          <div id="resLevelBar" class="meter-fill" style="width:0%;"></div>
        </div>

        <div style="font-size:12px; color:var(--text-muted); margin-bottom:14px;">
          Tensão de pico do sensor: <b id="resVoltage">-- V</b>
          <span id="resBaseline" style="display:block; font-size:11px; opacity:0.8;"></span>
        </div>

        <button class="btn btn-primary" onclick="resetToReady()">
          <span>🔄</span> Realizar Novo Teste
        </button>
      </div>
    </div>
  </div>

  <!-- Card do Placar de Líderes -->
  <div class="card">
    <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:8px;">
      <h2 style="font-size:16px; font-weight:700;">🏆 Placar de Líderes</h2>
      <span style="font-size:11px; color:var(--text-muted);">maior nível de cada um</span>
    </div>
    <div id="leaderboardContainer">
      <div class="empty-state">Carregando placar...</div>
    </div>
  </div>

  <!-- Card do Histórico -->
  <div class="card">
    <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:12px;">
      <h2 style="font-size:16px; font-weight:700;">📋 Histórico de Testes</h2>
      <span id="historyCountBadge" style="font-size:12px; color:var(--text-muted); font-weight:600;">0 registros</span>
    </div>

    <input type="text" id="historySearch" class="search-box" placeholder="🔍 Filtrar histórico por nome..." oninput="filterHistory()">

    <div class="table-container">
      <div id="historyTableContainer">
        <div class="empty-state">Carregando histórico...</div>
      </div>
    </div>

    <div class="btn-row">
      <button class="btn btn-secondary" onclick="exportCSV()">📥 Baixar CSV</button>
      <button class="btn btn-secondary" style="color:var(--rose);" onclick="clearHistory()">🗑️ Limpar</button>
    </div>
  </div>

  <script>
    let rawHistory = [];
    let isFetching = false;
    let durationInit = false;
    let failedRequests = 0;
    let lastHistoryRev = null;   // revisão do histórico já baixada
    let isLoadingHistory = false;

    const ANON = "Anonimo";

    const STATE_CONFIG = {
      warmup:  { label: "Aquecendo Sensor", cls: "badge-warmup" },
      ready:   { label: "Pronto para Teste", cls: "badge-ready" },
      testing: { label: "Soprando...", cls: "badge-testing" },
      result:  { label: "Resultado", cls: "badge-result" }
    };

    function setDisplay(id, show) {
      const el = document.getElementById(id);
      if (el) el.style.display = show ? "block" : "none";
    }

    async function fetchStatus() {
      if (isFetching) return;
      isFetching = true;

      try {
        const res = await fetch("/status", { cache: "no-store" });
        if (!res.ok) throw new Error("Status HTTP " + res.status);
        const data = await res.json();
        failedRequests = 0;

        // Atualiza status de conexão
        document.getElementById("connDot").className = "dot";
        document.getElementById("connText").textContent = "Conectado";

        // Bateria (só aparece se o firmware tiver BATTERY_ENABLED 1)
        const batInfo = document.getElementById("batteryInfo");
        batInfo.style.display = data.battery_enabled ? "flex" : "none";
        const batPct = Math.min(100, Math.max(0, data.battery_percentage || 0));
        const batVolts = (data.battery_voltage || 0).toFixed(2);
        document.getElementById("batteryPercent").textContent = batPct + "%";
        document.getElementById("batteryVolts").textContent = `(${batVolts}V)`;
        
        const batFill = document.getElementById("batteryFill");
        batFill.style.width = batPct + "%";
        if (batPct <= 20) batFill.style.background = "var(--rose)";
        else if (batPct <= 45) batFill.style.background = "var(--amber)";
        else batFill.style.background = "var(--primary)";

        // Campo de tempo: limites e valor inicial vêm do firmware (uma vez só)
        if (!durationInit && data.test_default_sec) {
          durationInit = true;
          const di = document.getElementById("durationInput");
          di.min = data.test_min_sec || 2;
          di.max = data.test_max_sec || 30;
          let saved = null;
          try { saved = localStorage.getItem("bafo_duration"); } catch (e) {}
          di.value = saved || data.test_default_sec;
        }

        // Badge principal de estado
        const st = data.state || "ready";
        const cfg = STATE_CONFIG[st] || { label: st, cls: "badge-ready" };
        const stBadge = document.getElementById("stateBadge");
        stBadge.textContent = cfg.label;
        stBadge.className = "badge " + cfg.cls;

        // Alterna blocos visíveis
        setDisplay("warmupBlock", st === "warmup");
        setDisplay("readyBlock", st === "ready");
        setDisplay("testingBlock", st === "testing");
        setDisplay("resultBlock", st === "result");

        if (st === "warmup") {
          const rem = data.warmup_remaining_sec || 0;
          const tot = data.warmup_total_sec || 60;
          document.getElementById("warmupTimer").textContent = rem + "s";
          const pct = tot > 0 ? Math.min(100, Math.round(((tot - rem) / tot) * 100)) : 0;
          document.getElementById("warmupProgress").style.width = pct + "%";
        }

        if (st === "testing") {
          const elap = data.test_elapsed_sec || 0;
          const tot = data.test_total_sec || 5;
          const rem = Math.max(0, tot - elap);
          document.getElementById("testingTimer").textContent = rem + "s";
          const pct = tot > 0 ? Math.min(100, Math.round((elap / tot) * 100)) : 0;
          document.getElementById("testingProgress").style.width = pct + "%";
        }

        if (st === "result") {
          document.getElementById("resName").textContent = displayName(data.last_name);
          const cat = data.last_category || "Sobrio";
          const badgeEl = document.getElementById("resCategoryBadge");
          badgeEl.textContent = cat.toUpperCase();
          badgeEl.className = "result-badge-big " + (
            cat === "Sobrio" ? "res-sobrio" :
            cat === "Atencao" ? "res-atencao" : "res-alterado"
          );

          const lvlPct = Math.round((data.last_level || 0) * 100);
          document.getElementById("resLevelPct").textContent = lvlPct + "%";
          document.getElementById("resLevelBar").style.width = Math.min(100, lvlPct) + "%";
          document.getElementById("resVoltage").textContent = (data.last_voltage || 0).toFixed(3) + " V";
          document.getElementById("resBaseline").textContent =
            "Ar limpo (baseline): " + (data.baseline_voltage || 0).toFixed(3) + " V" +
            (data.baseline_measured ? " — medido no aquecimento" : " — valor padrão");
        }

        document.getElementById("historyCountBadge").textContent = (data.history_count || 0) + " registros";

        // Só baixa o histórico de novo quando ele mudou no firmware
        if (data.history_rev !== undefined && data.history_rev !== lastHistoryRev) {
          loadHistory(data.history_rev);
        }

      } catch (err) {
        failedRequests++;
        if (failedRequests >= 2) {
          document.getElementById("connDot").className = "dot offline";
          document.getElementById("connText").textContent = "Reconectando...";
        }
      } finally {
        isFetching = false;
      }
    }

    async function startTest() {
      const nameInput = document.getElementById("nameInput");
      const name = nameInput.value.trim();
      const btn = document.getElementById("startBtn");
      const durInput = document.getElementById("durationInput");
      const lo = parseInt(durInput.min, 10) || 2, hi = parseInt(durInput.max, 10) || 30;
      const dur = parseInt(durInput.value, 10);
      if (!Number.isInteger(dur) || dur < lo || dur > hi) {
        alert("Informe um tempo de medição entre " + lo + " e " + hi + " segundos.");
        durInput.focus();
        return;
      }
      try { localStorage.setItem("bafo_duration", String(dur)); } catch (e) {}

      btn.disabled = true;
      btn.innerHTML = '<span>⏳</span> Iniciando...';

      try {
        // Nome vazio vai vazio: o firmware grava como "Anonimo"
        const res = await fetch("/test/start", {
          method: "POST",
          headers: { "Content-Type": "application/json" },
          body: JSON.stringify({ name: name, duration_sec: dur })
        });
        if (res.ok) {
          nameInput.value = "";   // só limpa se o teste realmente começou
        } else {
          const errData = await res.json().catch(() => ({}));
          alert(errData.error || "Não foi possível iniciar o teste no momento.");
        }
      } catch (e) {
        alert("Erro de comunicação ao iniciar o teste.");
      } finally {
        setTimeout(() => {
          btn.disabled = false;
          btn.innerHTML = '<span>🚀</span> Iniciar Teste';
          fetchStatus();
        }, 500);
      }
    }

    // Pede para a ESP32 sair da tela de resultado (senão o próximo /status
    // traria o resultado de volta)
    async function resetToReady() {
      try {
        await fetch("/test/reset", { method: "POST" });
      } catch (e) { /* o polling normal resolve */ }
      await fetchStatus();
      document.getElementById("nameInput").focus();
    }

    async function loadHistory(rev) {
      if (isLoadingHistory) return;
      isLoadingHistory = true;
      try {
        const res = await fetch("/history", { cache: "no-store" });
        if (!res.ok) return;
        rawHistory = await res.json();
        filterHistory();
        renderLeaderboard(rawHistory);
        // Marca a revisão como baixada só depois de dar certo
        lastHistoryRev = rev;
      } catch (e) {
        console.error("Erro ao carregar historico", e);
      } finally {
        isLoadingHistory = false;
      }
    }

    // "Anonimo" (firmware) / vazio -> "Anônimo" na tela
    function displayName(n) {
      return (!n || n === ANON || n === "Anônimo") ? "Anônimo" : n;
    }

    // Chave para juntar o mesmo participante: sem acento, minúsculo, sem
    // espaços extras ("João " e "joao" contam como a mesma pessoa)
    function nameKey(n) {
      return (n || "").normalize("NFD").replace(/[\u0300-\u036f]/g, "")
        .toLowerCase().replace(/\s+/g, " ").trim();
    }

    function renderLeaderboard(list) {
      const container = document.getElementById("leaderboardContainer");
      const best = new Map();
      (list || []).forEach(item => {
        const key = nameKey(item.name);
        if (!key || key === "anonimo") return; // anônimos não entram no placar
        const level = item.level || 0;
        const volt = item.voltage || 0;
        const cur = best.get(key);
        if (!cur) {
          best.set(key, { name: item.name, level, voltage: volt, category: item.category || "Sobrio", tests: 1 });
        } else {
          cur.tests++;
          if (level > cur.level || (level === cur.level && volt > cur.voltage)) {
            cur.level = level; cur.voltage = volt; cur.category = item.category || "Sobrio";
          }
          cur.name = item.name; // usa a grafia mais recente do nome
        }
      });

      const ranking = [...best.values()].sort((a, b) => b.level - a.level || b.voltage - a.voltage);
      if (!ranking.length) {
        container.innerHTML = '<div class="empty-state">Ninguém no placar ainda. Faça um teste com nome!</div>';
        return;
      }

      const pct = r => Math.round(r.level * 100) + "%";
      const slot = (r, place, medal) => r
        ? `<div class="podium-slot podium-${place}">
             <div class="podium-medal">${medal}</div>
             <div class="podium-name">${escapeHtml(r.name)}</div>
             <div class="podium-level">${pct(r)} · <span class="cat-tag cat-${r.category}">${r.category}</span></div>
             <div class="podium-bar">${place}º</div>
           </div>`
        : `<div class="podium-slot podium-${place} podium-empty">
             <div class="podium-medal">${medal}</div>
             <div class="podium-name">—</div>
             <div class="podium-level">&nbsp;</div>
             <div class="podium-bar">${place}º</div>
           </div>`;

      let html = '<div class="podium">' +
        slot(ranking[1], 2, "🥈") + slot(ranking[0], 1, "👑") + slot(ranking[2], 3, "🥉") +
        '</div>';

      const rest = ranking.slice(3, 10);
      if (rest.length) {
        html += '<ul class="rank-list">';
        rest.forEach((r, i) => {
          html += `<li class="rank-item">
            <span class="rank-pos">${i + 4}º</span>
            <span class="rank-name">${escapeHtml(r.name)} <span class="rank-tests">(${r.tests} teste${r.tests > 1 ? "s" : ""})</span></span>
            <span class="cat-tag cat-${r.category}">${r.category}</span>
            <span class="rank-level">${pct(r)}</span>
          </li>`;
        });
        html += '</ul>';
      }
      if (ranking.length > 10) {
        html += `<div class="rank-note">+${ranking.length - 10} participantes fora do top 10</div>`;
      }
      html += '<div class="rank-note">Brincadeira de festa — não é medição oficial. Se beber, não dirija.</div>';
      container.innerHTML = html;
    }

    function renderHistory(list) {
      const container = document.getElementById("historyTableContainer");
      if (!list || !list.length) {
        container.innerHTML = '<div class="empty-state">Nenhum teste registrado ainda.</div>';
        return;
      }

      let html = '<table><thead><tr><th>Nome</th><th>Nível</th><th>Status</th></tr></thead><tbody>';
      // Mais recentes primeiro
      for (let i = list.length - 1; i >= 0; i--) {
        const item = list[i];
        const lvlPct = Math.round((item.level || 0) * 100);
        const cat = item.category || "Sobrio";
        const catClass = "cat-" + cat;
        html += `<tr>
          <td><b>${escapeHtml(displayName(item.name))}</b></td>
          <td>${lvlPct}% <span style="font-size:10px; color:#64748b;">(${(item.voltage || 0).toFixed(2)}V)</span></td>
          <td><span class="cat-tag ${catClass}">${cat}</span></td>
        </tr>`;
      }
      html += '</tbody></table>';
      container.innerHTML = html;
    }

    function filterHistory() {
      const q = document.getElementById("historySearch").value.toLowerCase().trim();
      if (!q) {
        renderHistory(rawHistory);
        return;
      }
      const filtered = rawHistory.filter(item => (item.name || "").toLowerCase().includes(q));
      renderHistory(filtered);
    }

    async function clearHistory() {
      if (!confirm("Tem certeza que deseja apagar todos os testes do histórico?")) return;
      try {
        const res = await fetch("/history/clear", {
          method: "POST",
          headers: { "Content-Type": "application/json" },
          body: JSON.stringify({ confirm: "APAGAR" })
        });
        if (!res.ok) {
          const errData = await res.json().catch(() => ({}));
          alert(errData.error || "Não foi possível limpar o histórico.");
          return;
        }
        rawHistory = [];
        renderHistory([]);
        renderLeaderboard([]);
        fetchStatus();
      } catch (e) {
        alert("Erro ao limpar histórico.");
      }
    }

    function exportCSV() {
      if (!rawHistory || !rawHistory.length) {
        alert("Nenhum histórico para exportar.");
        return;
      }
      let csv = "ID,Nome,Nivel_Percentual,Categoria,Tensao_V,ADC_Raw\n";
      rawHistory.forEach(item => {
        const cleanName = displayName(item.name).replace(/"/g, '""');
        csv += `${item.id},"${cleanName}",${Math.round((item.level || 0) * 100)},${item.category},${(item.voltage || 0).toFixed(3)},${item.raw_adc || 0}\n`;
      });
      const blob = new Blob([csv], { type: "text/csv;charset=utf-8;" });
      const url = URL.createObjectURL(blob);
      const a = document.createElement("a");
      a.href = url;
      a.download = `bafometro_historico_${new Date().toISOString().slice(0,10)}.csv`;
      document.body.appendChild(a);
      a.click();
      document.body.removeChild(a);
    }

    function escapeHtml(str) {
      const p = document.createElement("p");
      p.textContent = str;
      return p.innerHTML;
    }

    // Polling inicial e periódico
    // O histórico é baixado automaticamente pelo fetchStatus quando
    // history_rev muda; o intervalo longo é só uma rede de segurança
    fetchStatus();
    setInterval(fetchStatus, 700);
    setInterval(() => { lastHistoryRev = null; }, 30000);
  </script>
</body>
</html>
)rawliteral";
