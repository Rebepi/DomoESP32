#ifndef HTML_PAGE_H
#define HTML_PAGE_H

const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>ESP32 WiFi Setup</title>
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body {
    font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', sans-serif;
    background: #0f172a; min-height: 100vh;
    display: flex; align-items: center; justify-content: center; padding: 20px;
  }
  .card {
    background: #1e293b; border-radius: 20px; padding: 32px 28px;
    width: 100%; max-width: 400px; border: 1px solid #334155;
  }
  .top-bar {
    display: flex; align-items: center; justify-content: space-between; margin-bottom: 28px;
  }
  .logo {
    width: 46px; height: 46px; background: #3b82f6; border-radius: 13px;
    display: flex; align-items: center; justify-content: center;
  }
  .logo svg { width: 24px; height: 24px; }
  .panel-link {
    display: flex; align-items: center; gap: 6px;
    background: #0f172a; border: 1px solid #3b82f6;
    border-radius: 10px; padding: 8px 14px;
    color: #60a5fa; font-size: 12px; font-weight: 600;
    text-decoration: none; transition: opacity .2s;
  }
  .panel-link:hover { opacity: .8; }
  h1 { color: #f1f5f9; font-size: 20px; font-weight: 600; margin-bottom: 4px; }
  .subtitle { color: #64748b; font-size: 13px; margin-bottom: 28px; }
  .field { margin-bottom: 16px; }
  .field label {
    display: block; color: #94a3b8; font-size: 11px; font-weight: 600;
    text-transform: uppercase; letter-spacing: .07em; margin-bottom: 8px;
  }
  .field input {
    width: 100%; padding: 12px 14px; background: #0f172a;
    border: 1.5px solid #334155; border-radius: 11px;
    color: #f1f5f9; font-size: 15px; outline: none; transition: border-color .2s;
  }
  .field input:focus { border-color: #3b82f6; }
  .field input::placeholder { color: #475569; }
  .pass-wrap { position: relative; }
  .pass-wrap input { padding-right: 46px; }
  .eye-btn {
    position: absolute; right: 12px; top: 50%; transform: translateY(-50%);
    background: none; border: none; cursor: pointer; padding: 4px;
    color: #64748b; display: flex; align-items: center; transition: color .2s;
  }
  .eye-btn:hover { color: #94a3b8; }
  .eye-btn svg { width: 18px; height: 18px; }
  .btn {
    width: 100%; padding: 13px; border-radius: 11px; font-size: 15px;
    font-weight: 600; cursor: pointer; border: none;
    display: flex; align-items: center; justify-content: center;
    gap: 8px; transition: opacity .2s, transform .1s; text-decoration: none;
  }
  .btn:active { transform: scale(.98); }
  .btn-primary { background: #3b82f6; color: white; margin-top: 8px; }
  .btn-primary:hover { opacity: .88; }
  .btn-danger {
    background: rgba(239,68,68,.1); color: #f87171;
    border: 1px solid rgba(239,68,68,.3); margin-top: 10px;
  }
  .btn-danger:hover { opacity: .85; }
  .connected-box {
    background: #052e16; border: 1px solid #166534;
    border-radius: 16px; padding: 22px 18px; margin-bottom: 20px;
  }
  .connected-header {
    display: flex; align-items: center; gap: 10px; margin-bottom: 16px;
  }
  .dot {
    width: 9px; height: 9px; border-radius: 50%; background: #22c55e;
    box-shadow: 0 0 0 3px rgba(34,197,94,.2); flex-shrink: 0;
  }
  .connected-title { color: #4ade80; font-size: 15px; font-weight: 600; }
  .info-row {
    display: flex; justify-content: space-between; align-items: center;
    padding: 9px 0; border-bottom: 1px solid rgba(34,197,94,.1); font-size: 13px;
  }
  .info-row:last-of-type { border-bottom: none; }
  .info-label { color: #4ade80; opacity: .65; }
  .info-val { color: #f1f5f9; font-weight: 500; }
  .info-val.mono { color: #38bdf8; font-family: monospace; }
  .result { margin-top: 18px; border-radius: 12px; padding: 14px 16px; }
  .result.ok   { background: #052e16; border: 1px solid #166534; }
  .result.fail { background: #1c0a09; border: 1px solid #7f1d1d; }
  .result-title { font-size: 14px; font-weight: 600; margin-bottom: 5px; }
  .result.ok   .result-title { color: #4ade80; }
  .result.fail .result-title { color: #f87171; }
  .result-body { color: #94a3b8; font-size: 13px; line-height: 1.6; }
  .result-body span { color: #38bdf8; font-weight: 500; }
  .go-panel {
    display: block; margin-top: 10px; padding: 10px;
    background: #0f172a; border: 1px solid #3b82f6; border-radius: 10px;
    color: #60a5fa; font-size: 13px; font-weight: 600;
    text-decoration: none; text-align: center; transition: opacity .2s;
  }
  .go-panel:hover { opacity: .8; }
</style>
</head>
<body>
<div class="card">
  <div class="top-bar">
    <div class="logo">
      <svg viewBox="0 0 24 24" fill="none" stroke="white" stroke-width="2" stroke-linecap="round">
        <path d="M1.5 8.5a13 13 0 0121 0"/>
        <path d="M5 12a10 10 0 0114 0"/>
        <path d="M8.5 15.5a6 6 0 017 0"/>
        <circle cx="12" cy="19" r="1" fill="white" stroke="none"/>
      </svg>
    </div>
    <a href="/home" class="panel-link">
      <svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round">
        <path d="M3 9l9-7 9 7v11a2 2 0 01-2 2H5a2 2 0 01-2-2z"/>
        <polyline points="9 22 9 12 15 12 15 22"/>
      </svg>
      Panel
    </a>
  </div>

  {{#if_sta_ok}}
  <h1>Conectado</h1>
  <p class="subtitle">El ESP32 tiene acceso a internet</p>
  <div class="connected-box">
    <div class="connected-header">
      <div class="dot"></div>
      <span class="connected-title">Conexion activa</span>
    </div>
    <div class="info-row">
      <span class="info-label">Red WiFi</span>
      <span class="info-val">{{SSID}}</span>
    </div>
    <div class="info-row">
      <span class="info-label">IP del ESP32</span>
      <span class="info-val mono">{{IP}}</span>
    </div>
    <div class="info-row">
      <span class="info-label">AP activo</span>
      <span class="info-val">{{AP_SSID}}</span>
    </div>
    <div class="info-row">
      <span class="info-label">NAT</span>
      <span class="info-val" style="color:#4ade80">Activo</span>
    </div>
  </div>
  <a href="/home" class="btn btn-primary" style="margin-top:0">
    <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round">
      <path d="M3 9l9-7 9 7v11a2 2 0 01-2 2H5a2 2 0 01-2-2z"/>
      <polyline points="9 22 9 12 15 12 15 22"/>
    </svg>
    Abrir Panel
  </a>
  <a href="/disconnect" class="btn btn-danger">
    <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
      <line x1="18" y1="6" x2="6" y2="18"/><line x1="6" y1="6" x2="18" y2="18"/>
    </svg>
    Cambiar de red
  </a>
  {{/if_sta_ok}}

  {{#if_sta_cfg}}
  <h1>WiFi Setup</h1>
  <p class="subtitle">Ingresa los datos de tu red</p>
  <form id="wifi-form" action="/connect" method="POST">
    <div class="field">
      <label>Nombre de la red (SSID)</label>
      <input type="text" name="ssid" placeholder="Nombre exacto del WiFi" required autocomplete="off" autocorrect="off" autocapitalize="none" spellcheck="false">
    </div>
    <div class="field">
      <label>Contrasena</label>
      <div class="pass-wrap">
        <input type="password" id="pass-input" name="password" placeholder="Contrasena del WiFi" autocomplete="off">
        <button type="button" class="eye-btn" onclick="togglePass()">
          <svg id="eye-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
            <path d="M1 12s4-8 11-8 11 8 11 8-4 8-11 8-11-8-11-8z"/>
            <circle cx="12" cy="12" r="3"/>
          </svg>
        </button>
      </div>
    </div>
    <button type="submit" class="btn btn-primary" id="btn-connect">
      <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round">
        <path d="M1.5 8.5a13 13 0 0121 0"/>
        <path d="M5 12a10 10 0 0114 0"/>
        <path d="M8.5 15.5a6 6 0 017 0"/>
        <circle cx="12" cy="19" r="1" fill="white" stroke="none"/>
      </svg>
      Conectar
    </button>
  </form>

  {{#if_fail}}
  <div class="result fail">
    <div class="result-title">Conexion fallida</div>
    <div class="result-body">Verifica el nombre y la contrasena e intenta de nuevo.</div>
  </div>
  {{/if_fail}}
  {{/if_sta_cfg}}

</div>
<script>
  function togglePass() {
    var input = document.getElementById('pass-input');
    var icon  = document.getElementById('eye-icon');
    var show  = input.type === 'password';
    input.type = show ? 'text' : 'password';
    icon.innerHTML = show
      ? '<path d="M17.94 17.94A10.07 10.07 0 0112 20c-7 0-11-8-11-8a18.45 18.45 0 015.06-5.94"/><path d="M9.9 4.24A9.12 9.12 0 0112 4c7 0 11 8 11 8a18.5 18.5 0 01-2.16 3.19"/><line x1="1" y1="1" x2="23" y2="23"/>'
      : '<path d="M1 12s4-8 11-8 11 8 11 8-4 8-11 8-11-8-11-8z"/><circle cx="12" cy="12" r="3"/>';
  }
  var form = document.getElementById('wifi-form');
  if (form) {
    form.addEventListener('submit', function() {
      var btn = document.getElementById('btn-connect');
      btn.innerHTML = '<span style="display:inline-block;width:14px;height:14px;border:2px solid rgba(255,255,255,.3);border-top-color:white;border-radius:50%;animation:spin .7s linear infinite;vertical-align:middle;margin-right:8px"></span>Conectando...';
      btn.disabled = true;
    });
  }
</script>
</body>
</html>
)rawliteral";

#endif