#ifndef HTML_HOME_BODY_H
#define HTML_HOME_BODY_H

const char HTML_HOME_BODY[] PROGMEM = R"rawliteral(
<div class="toast" id="toast"></div>
<div class="overlay" id="overlay">
  <div class="ov-spinner"></div>
  <div class="ov-text" id="ov-text">Procesando...</div>
</div>

<div id="view-login" class="view active">
  <div class="login-card">
    <div class="brand">
      <div class="brand-icon">
        <svg width="22" height="22" viewBox="0 0 24 24" fill="none" stroke="white" stroke-width="2.2" stroke-linecap="round">
          <path d="M3 9l9-7 9 7v11a2 2 0 01-2 2H5a2 2 0 01-2-2z"/>
          <polyline points="9 22 9 12 15 12 15 22"/>
        </svg>
      </div>
      <span class="brand-name">Casa Inteligente</span>
    </div>
    <div class="cam-circle" id="cam-circle">
      <img id="login-preview" src="" alt="">
      <div class="cam-placeholder" id="cam-placeholder">
        <svg width="40" height="40" viewBox="0 0 24 24" fill="none" stroke="#334155" stroke-width="1.5" stroke-linecap="round">
          <path d="M20 21v-2a4 4 0 00-4-4H8a4 4 0 00-4 4v2"/>
          <circle cx="12" cy="7" r="4"/>
        </svg>
        <span>Selecciona una foto</span>
      </div>
    </div>
    <p class="scan-status" id="scan-status">Toma o selecciona una foto de tu rostro</p>
    <input type="file" id="login-file" accept="image/*" capture="user" style="display:none;">
    <button class="btn btn-secondary" onclick="document.getElementById('login-file').click()">
      <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
        <path d="M23 19a2 2 0 01-2 2H3a2 2 0 01-2-2V8a2 2 0 012-2h4l2-3h6l2 3h4a2 2 0 012 2z"/>
        <circle cx="12" cy="13" r="4"/>
      </svg>
      Tomar Foto
    </button>
    <button class="btn btn-primary" id="btn-scan" onclick="doScanFace()" disabled>
      <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
        <path d="M1 12s4-8 11-8 11 8 11 8-4 8-11 8-11-8-11-8z"/>
        <circle cx="12" cy="12" r="3"/>
      </svg>
      Escanear Cara
    </button>
    <button class="btn btn-secondary" onclick="nav('register')">
      <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
        <path d="M16 21v-2a4 4 0 00-4-4H6a4 4 0 00-4 4v2"/>
        <circle cx="9" cy="7" r="4"/>
        <line x1="19" y1="8" x2="19" y2="14"/>
        <line x1="22" y1="11" x2="16" y2="11"/>
      </svg>
      Registrar nueva persona
    </button>
    <div class="wifi-link-row">
      <a href="/" class="btn btn-ghost">
        <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
          <path d="M1.5 8.5a13 13 0 0121 0"/>
          <path d="M5 12a10 10 0 0114 0"/>
          <path d="M8.5 15.5a6 6 0 017 0"/>
          <circle cx="12" cy="19" r="1" fill="currentColor" stroke="none"/>
        </svg>
        Configurar WiFi
      </a>
    </div>
  </div>
</div>

<div id="view-dashboard" class="view">
  <div class="dash-header">
    <div class="dash-left">
      <div class="avatar" id="user-av">?</div>
      <div style="min-width:0">
        <div class="greet-sub">Bienvenido de vuelta</div>
        <div class="greet-name" id="user-name">Usuario</div>
      </div>
    </div>
    <div class="dash-right">
      <a class="voice-btn" href="{{BACKEND_URL}}/voice.html" target="_blank" title="Control de voz">
        <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
          <path d="M12 1a3 3 0 0 0-3 3v8a3 3 0 0 0 6 0V4a3 3 0 0 0-3-3z"/>
          <path d="M19 10v2a7 7 0 0 1-14 0v-2"/>
          <line x1="12" y1="19" x2="12" y2="23"/>
          <line x1="8" y1="23" x2="16" y2="23"/>
        </svg>
      </a>
      <button class="logout-btn" onclick="logout()">Salir</button>
    </div>
  </div>
  <div class="dash-body">

    <div class="door-card" id="door-card">
      <div class="door-top">
        <div class="door-info">
          <div class="door-icon" id="door-icon">
            <svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
              <rect x="3" y="11" width="18" height="11" rx="2" ry="2"/>
              <path d="M7 11V7a5 5 0 0 1 10 0v4"/>
            </svg>
          </div>
          <div>
            <div class="door-name">Puerta Principal</div>
            <div class="door-hint" id="door-hint">Toca para abrir</div>
          </div>
        </div>
        <span class="status-pill pill-locked" id="door-pill">Cerrada</span>
      </div>
      <button class="door-action open-btn" id="door-action" onclick="toggleDoor()">
        <svg width="17" height="17" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
          <rect x="3" y="11" width="18" height="11" rx="2" ry="2"/>
          <path d="M7 11V7a5 5 0 0 1 9.9-1"/>
        </svg>
        Abrir Puerta
      </button>
    </div>

    <div class="room-section">
      <div class="room-top">
        <div class="room-label">Sala de Estar</div>
        <span class="on-count" id="cnt-sala">0 encendidos</span>
      </div>
      <div class="device-grid">
        <div class="dev" id="d-sala_techo">
          <div class="dev-top" onclick="toggle('sala_techo')"><span class="dev-name">Techo</span><div class="toggle"></div></div>
          <div class="dim-wrap"><input type="range" class="dim-slider" id="s-sala_techo" min="0" max="100" value="0" oninput="setDim('sala_techo',this.value)"><span class="dim-pct" id="v-sala_techo">0%</span></div>
        </div>
        <div class="dev" id="d-sala_lampara">
          <div class="dev-top" onclick="toggle('sala_lampara')"><span class="dev-name">Lampara</span><div class="toggle"></div></div>
        </div>
        <div class="dev" id="d-sala_tv">
          <div class="dev-top" onclick="toggle('sala_tv')"><span class="dev-name">Televisor</span><div class="toggle"></div></div>
        </div>
        <div class="dev" id="d-sala_ventilador">
          <div class="dev-top" onclick="toggle('sala_ventilador')"><span class="dev-name">Ventilador</span><div class="toggle"></div></div>
        </div>
      </div>
    </div>

    <div class="room-section">
      <div class="room-top">
        <div class="room-label">Dormitorio</div>
        <span class="on-count" id="cnt-dorm">0 encendidos</span>
      </div>
      <div class="device-grid">
        <div class="dev" id="d-dorm_techo">
          <div class="dev-top" onclick="toggle('dorm_techo')"><span class="dev-name">Techo</span><div class="toggle"></div></div>
          <div class="dim-wrap"><input type="range" class="dim-slider" id="s-dorm_techo" min="0" max="100" value="0" oninput="setDim('dorm_techo',this.value)"><span class="dim-pct" id="v-dorm_techo">0%</span></div>
        </div>
        <div class="dev" id="d-dorm_lampara">
          <div class="dev-top" onclick="toggle('dorm_lampara')"><span class="dev-name">Lampara</span><div class="toggle"></div></div>
        </div>
        <div class="dev" id="d-dorm_ac">
          <div class="dev-top" onclick="toggle('dorm_ac')"><span class="dev-name">Aire Acond.</span><div class="toggle"></div></div>
        </div>
        <div class="dev" id="d-dorm_ventilador">
          <div class="dev-top" onclick="toggle('dorm_ventilador')"><span class="dev-name">Ventilador</span><div class="toggle"></div></div>
        </div>
      </div>
    </div>

    <div class="room-section">
      <div class="room-top">
        <div class="room-label">Cocina</div>
        <span class="on-count" id="cnt-coc">0 encendidos</span>
      </div>
      <div class="device-grid">
        <div class="dev" id="d-cocina_techo">
          <div class="dev-top" onclick="toggle('cocina_techo')"><span class="dev-name">Techo</span><div class="toggle"></div></div>
          <div class="dim-wrap"><input type="range" class="dim-slider" id="s-cocina_techo" min="0" max="100" value="0" oninput="setDim('cocina_techo',this.value)"><span class="dim-pct" id="v-cocina_techo">0%</span></div>
        </div>
        <div class="dev" id="d-cocina_extractor">
          <div class="dev-top" onclick="toggle('cocina_extractor')"><span class="dev-name">Extractor</span><div class="toggle"></div></div>
        </div>
      </div>
    </div>

    <div class="room-section">
      <div class="room-top">
        <div class="room-label">Bano</div>
        <span class="on-count" id="cnt-bano">0 encendidos</span>
      </div>
      <div class="device-grid">
        <div class="dev" id="d-bano_techo">
          <div class="dev-top" onclick="toggle('bano_techo')"><span class="dev-name">Luz</span><div class="toggle"></div></div>
          <div class="dim-wrap"><input type="range" class="dim-slider" id="s-bano_techo" min="0" max="100" value="0" oninput="setDim('bano_techo',this.value)"><span class="dim-pct" id="v-bano_techo">0%</span></div>
        </div>
        <div class="dev" id="d-bano_extractor">
          <div class="dev-top" onclick="toggle('bano_extractor')"><span class="dev-name">Extractor</span><div class="toggle"></div></div>
        </div>
      </div>
    </div>

    <div class="room-section">
      <div class="room-top">
        <div class="room-label">Exterior</div>
        <span class="on-count" id="cnt-ext">0 encendidos</span>
      </div>
      <div class="device-grid">
        <div class="dev" id="d-ext_entrada">
          <div class="dev-top" onclick="toggle('ext_entrada')"><span class="dev-name">Entrada</span><div class="toggle"></div></div>
          <div class="dim-wrap"><input type="range" class="dim-slider" id="s-ext_entrada" min="0" max="100" value="0" oninput="setDim('ext_entrada',this.value)"><span class="dim-pct" id="v-ext_entrada">0%</span></div>
        </div>
        <div class="dev" id="d-ext_jardin">
          <div class="dev-top" onclick="toggle('ext_jardin')"><span class="dev-name">Jardin</span><div class="toggle"></div></div>
          <div class="dim-wrap"><input type="range" class="dim-slider" id="s-ext_jardin" min="0" max="100" value="0" oninput="setDim('ext_jardin',this.value)"><span class="dim-pct" id="v-ext_jardin">0%</span></div>
        </div>
      </div>
    </div>

    <div class="room-section">
      <div class="room-top">
        <div class="room-label" style="display:flex;align-items:center;gap:7px">
          <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="#3b82f6" stroke-width="2" stroke-linecap="round">
            <path d="M12 1a3 3 0 0 0-3 3v8a3 3 0 0 0 6 0V4a3 3 0 0 0-3-3z"/>
            <path d="M19 10v2a7 7 0 0 1-14 0v-2"/>
            <line x1="12" y1="19" x2="12" y2="23"/>
            <line x1="8" y1="23" x2="16" y2="23"/>
          </svg>
          Sensor de Palmadas
        </div>
        <span class="on-count" id="clap-status-pill">Inactivo</span>
      </div>

      <div class="clap-row">
        <div class="clap-badge">1 palmada</div>
        <select class="field-select" id="clap-target-1">
          <option value="none">Ninguno</option>
          <option value="door">Puerta Principal</option>
          <optgroup label="Sala">
            <option value="sala_techo">Techo</option>
            <option value="sala_lampara">Lampara</option>
            <option value="sala_tv">Televisor</option>
            <option value="sala_ventilador">Ventilador</option>
          </optgroup>
          <optgroup label="Dormitorio">
            <option value="dorm_techo">Techo</option>
            <option value="dorm_lampara">Lampara</option>
            <option value="dorm_ac">Aire Acond.</option>
            <option value="dorm_ventilador">Ventilador</option>
          </optgroup>
          <optgroup label="Cocina">
            <option value="cocina_techo">Techo</option>
            <option value="cocina_extractor">Extractor</option>
          </optgroup>
          <optgroup label="Bano">
            <option value="bano_techo">Luz</option>
            <option value="bano_extractor">Extractor</option>
          </optgroup>
          <optgroup label="Exterior">
            <option value="ext_entrada">Entrada</option>
            <option value="ext_jardin">Jardin</option>
          </optgroup>
        </select>
      </div>

      <div class="clap-row">
        <div class="clap-badge">2 palmadas</div>
        <select class="field-select" id="clap-target-2">
          <option value="none">Ninguno</option>
          <option value="door">Puerta Principal</option>
          <optgroup label="Sala">
            <option value="sala_techo">Techo</option>
            <option value="sala_lampara">Lampara</option>
            <option value="sala_tv">Televisor</option>
            <option value="sala_ventilador">Ventilador</option>
          </optgroup>
          <optgroup label="Dormitorio">
            <option value="dorm_techo">Techo</option>
            <option value="dorm_lampara">Lampara</option>
            <option value="dorm_ac">Aire Acond.</option>
            <option value="dorm_ventilador">Ventilador</option>
          </optgroup>
          <optgroup label="Cocina">
            <option value="cocina_techo">Techo</option>
            <option value="cocina_extractor">Extractor</option>
          </optgroup>
          <optgroup label="Bano">
            <option value="bano_techo">Luz</option>
            <option value="bano_extractor">Extractor</option>
          </optgroup>
          <optgroup label="Exterior">
            <option value="ext_entrada">Entrada</option>
            <option value="ext_jardin">Jardin</option>
          </optgroup>
        </select>
      </div>

      <div class="clap-row">
        <div class="clap-badge">3 palmadas</div>
        <select class="field-select" id="clap-target-3">
          <option value="none">Ninguno</option>
          <option value="door">Puerta Principal</option>
          <optgroup label="Sala">
            <option value="sala_techo">Techo</option>
            <option value="sala_lampara">Lampara</option>
            <option value="sala_tv">Televisor</option>
            <option value="sala_ventilador">Ventilador</option>
          </optgroup>
          <optgroup label="Dormitorio">
            <option value="dorm_techo">Techo</option>
            <option value="dorm_lampara">Lampara</option>
            <option value="dorm_ac">Aire Acond.</option>
            <option value="dorm_ventilador">Ventilador</option>
          </optgroup>
          <optgroup label="Cocina">
            <option value="cocina_techo">Techo</option>
            <option value="cocina_extractor">Extractor</option>
          </optgroup>
          <optgroup label="Bano">
            <option value="bano_techo">Luz</option>
            <option value="bano_extractor">Extractor</option>
          </optgroup>
          <optgroup label="Exterior">
            <option value="ext_entrada">Entrada</option>
            <option value="ext_jardin">Jardin</option>
          </optgroup>
        </select>
      </div>

      <button class="btn btn-primary" onclick="saveClapConfig()" style="padding:11px;margin-top:4px">
        <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round">
          <polyline points="20 6 9 17 4 12"/>
        </svg>
        Guardar configuracion
      </button>
    </div>

    <div class="dash-actions">
      <button class="btn btn-secondary" onclick="nav('register')">
        <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
          <path d="M16 21v-2a4 4 0 00-4-4H6a4 4 0 00-4 4v2"/>
          <circle cx="9" cy="7" r="4"/>
          <line x1="19" y1="8" x2="19" y2="14"/>
          <line x1="22" y1="11" x2="16" y2="11"/>
        </svg>
        Registrar nueva persona
      </button>
      <button class="btn btn-danger" onclick="allOff()">
        <svg width="15" height="15" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
          <path d="M18.36 6.64a9 9 0 1 1-12.73 0"/>
          <line x1="12" y1="2" x2="12" y2="12"/>
        </svg>
        Apagar todo
      </button>
    </div>
  </div>
</div>

<div id="view-register" class="view">
  <div class="reg-header">
    <div class="back-btn" onclick="goBack()">
      <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
        <line x1="19" y1="12" x2="5" y2="12"/>
        <polyline points="12 19 5 12 12 5"/>
      </svg>
    </div>
    <span class="reg-title-text">Registrar Persona</span>
  </div>
  <div class="reg-body">
    <div class="steps">
      <div class="step-item active" id="st1"><span class="step-num">1</span><span>Datos</span></div>
      <div class="step-line"></div>
      <div class="step-item" id="st2"><span class="step-num">2</span><span>Foto</span></div>
      <div class="step-line"></div>
      <div class="step-item" id="st3"><span class="step-num">3</span><span>Listo</span></div>
    </div>
    <div class="field">
      <label class="field-label">Nombre completo</label>
      <input type="text" class="field-input" id="reg-name" placeholder="Ej: Juan Perez">
    </div>
    <div class="field">
      <label class="field-label">Rol / Acceso</label>
      <select class="field-select" id="reg-role" style="background:#1e293b">
        <option value="USER">Residente</option>
        <option value="ADMIN">Administrador</option>
        <option value="GUEST">Invitado temporal</option>
      </select>
    </div>
    <label class="field-label">Foto del rostro</label>
    <div class="cam-reg" id="cam-reg" onclick="document.getElementById('reg-file').click()">
      <svg width="40" height="40" viewBox="0 0 24 24" fill="none" stroke="#334155" stroke-width="1.5" stroke-linecap="round">
        <path d="M23 19a2 2 0 01-2 2H3a2 2 0 01-2-2V8a2 2 0 012-2h4l2-3h6l2 3h4a2 2 0 012 2z"/>
        <circle cx="12" cy="13" r="4"/>
      </svg>
      <span>Toca aqui para tomar o seleccionar foto</span>
    </div>
    <input type="file" id="reg-file" accept="image/*" capture="user" style="display:none;">
    <div class="preview-wrap" id="preview-wrap">
      <img id="preview-img" src="" alt="Foto capturada">
    </div>
    <p class="cap-tip" id="cap-tip">Presiona el area de arriba para tomar la foto</p>
    <div class="btn-row">
      <button class="btn btn-secondary" id="btn-retake" onclick="retake()" style="display:none;">
        <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
          <polyline points="1 4 1 10 7 10"/>
          <path d="M3.51 15a9 9 0 1 0 .49-3.5"/>
        </svg>
        Retomar
      </button>
      <button class="btn btn-primary" id="btn-cap" onclick="document.getElementById('reg-file').click()">
        <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
          <path d="M23 19a2 2 0 01-2 2H3a2 2 0 01-2-2V8a2 2 0 012-2h4l2-3h6l2 3h4a2 2 0 012 2z"/>
          <circle cx="12" cy="13" r="4"/>
        </svg>
        Capturar Foto
      </button>
    </div>
    <button class="btn btn-success" id="btn-reg" onclick="registerPerson()" disabled>
      <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round">
        <polyline points="20 6 9 17 4 12"/>
      </svg>
      Registrar Persona
    </button>
  </div>
</div>
)rawliteral";

#endif