#ifndef HTML_HOME_JS_H
#define HTML_HOME_JS_H

const char HTML_HOME_JS[] PROGMEM = R"rawliteral(
  var BACKEND  = "{{BACKEND_URL}}";
  var ESP_BASE = "";

  var currentUser    = null;
  var capturedFile   = null;
  var loginFile      = null;
  var doorOpen       = false;
  var prevView       = 'login';
  var autoCloseTimer = null;
  var statusInterval = null;

  var LOCK_SVG   = '<svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="11" width="18" height="11" rx="2" ry="2"/><path d="M7 11V7a5 5 0 0 1 10 0v4"/></svg>';
  var UNLOCK_SVG = '<svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="11" width="18" height="11" rx="2" ry="2"/><path d="M7 11V7a5 5 0 0 1 9.9-1"/></svg>';

  var devState = {
    sala_techo:0, sala_lampara:0, sala_tv:0, sala_ventilador:0,
    dorm_techo:0, dorm_lampara:0, dorm_ac:0, dorm_ventilador:0,
    cocina_techo:0, cocina_extractor:0,
    bano_techo:0, bano_extractor:0,
    ext_entrada:0, ext_jardin:0
  };

  var dimState = {
    sala_techo:100, sala_lampara:100, sala_tv:100, sala_ventilador:100,
    dorm_techo:100, dorm_lampara:100, dorm_ac:100, dorm_ventilador:100,
    cocina_techo:100, cocina_extractor:100,
    bano_techo:100, bano_extractor:100,
    ext_entrada:100, ext_jardin:100
  };

  var roomGroups = {
    'cnt-sala': ['sala_techo','sala_lampara','sala_tv','sala_ventilador'],
    'cnt-dorm': ['dorm_techo','dorm_lampara','dorm_ac','dorm_ventilador'],
    'cnt-coc':  ['cocina_techo','cocina_extractor'],
    'cnt-bano': ['bano_techo','bano_extractor'],
    'cnt-ext':  ['ext_entrada','ext_jardin']
  };

  function buzzerEvent(pattern) {
    fetch(ESP_BASE + '/api/buzzer', {
      method: 'POST',
      headers: {'Content-Type': 'application/json'},
      body: JSON.stringify({pattern: pattern})
    }).catch(function() {});
  }

  function loadClapConfig() {
    fetch(ESP_BASE + '/api/clap-config')
      .then(function(r) { return r.json(); })
      .then(function(d) {
        d.configs.forEach(function(cfg) {
          var sel = document.getElementById('clap-target-' + cfg.count);
          if (sel) sel.value = cfg.target;
        });
        updateClapPill(d.configs);
      })
      .catch(function() {});
  }

  function saveClapConfig() {
    var configs = [1, 2, 3].map(function(n) {
      return {
        count:  n,
        target: document.getElementById('clap-target-' + n).value
      };
    });
    fetch(ESP_BASE + '/api/clap-config', {
      method: 'POST',
      headers: {'Content-Type': 'application/json'},
      body: JSON.stringify({configs: configs})
    })
    .then(function(r) { return r.json(); })
    .then(function() {
      toast('Configuracion guardada', 'success');
      updateClapPill(configs);
    })
    .catch(function() { toast('Error al guardar', 'error'); });
  }

  function updateClapPill(configs) {
    var pill   = document.getElementById('clap-status-pill');
    if (!pill) return;
    var active = configs.filter(function(c) { return c.target && c.target !== 'none'; }).length;
    pill.textContent = active === 0 ? 'Inactivo' : active + ' activo' + (active > 1 ? 's' : '');
  }

  document.getElementById('login-file').addEventListener('change', function(e) {
    var file = e.target.files[0];
    if (!file) return;
    loginFile = file;
    var reader = new FileReader();
    reader.onload = function(ev) {
      var preview = document.getElementById('login-preview');
      preview.src = ev.target.result;
      preview.style.display = 'block';
      document.getElementById('cam-placeholder').style.display = 'none';
      document.getElementById('btn-scan').disabled = false;
      setScanStatus('Foto lista. Presiona Escanear.', '');
    };
    reader.readAsDataURL(file);
  });

  document.getElementById('reg-file').addEventListener('change', function(e) {
    var file = e.target.files[0];
    if (!file) return;
    capturedFile = file;
    var reader = new FileReader();
    reader.onload = function(ev) {
      document.getElementById('preview-img').src = ev.target.result;
      document.getElementById('preview-wrap').style.display = 'block';
      document.getElementById('cam-reg').style.display = 'none';
      document.getElementById('btn-cap').style.display = 'none';
      document.getElementById('btn-retake').style.display = 'flex';
      document.getElementById('btn-reg').disabled = false;
      document.getElementById('cap-tip').innerHTML = 'Foto lista. Presiona <strong>Registrar Persona</strong>.';
      document.getElementById('st2').className = 'step-item done';
      document.getElementById('st3').className = 'step-item active';
      toast('Foto lista', 'success');
    };
    reader.readAsDataURL(file);
  });

  function nav(target) {
    var cur = document.querySelector('.view.active');
    prevView = cur ? cur.id.replace('view-','') : 'login';
    document.querySelectorAll('.view').forEach(function(v){ v.classList.remove('active'); });
    document.getElementById('view-'+target).classList.add('active');
    if (target === 'dashboard') {
      loadStatus();
      loadClapConfig();
      if (!statusInterval) {
        statusInterval = setInterval(loadStatus, 4000);
      }
    } else {
      clearInterval(statusInterval);
      statusInterval = null;
      if (target === 'register') resetReg();
    }
  }

  function goBack() { nav(currentUser ? 'dashboard' : 'login'); }

  function doScanFace() {
    if (!loginFile) { toast('Toma una foto primero', 'error'); return; }
    setScanStatus('Analizando rostro...', 'scanning');
    var btn = document.getElementById('btn-scan');
    btn.disabled = true;
    btn.innerHTML = '<span style="display:inline-block;width:14px;height:14px;border:2px solid rgba(255,255,255,.3);border-top-color:white;border-radius:50%;animation:spin .7s linear infinite;margin-right:6px;vertical-align:middle;"></span>Escaneando...';
    var formData = new FormData();
    formData.append('photo', loginFile);
    fetch(BACKEND + '/api/auth/login-face', { method: 'POST', body: formData })
      .then(function(r) { return r.json().then(function(data) { return { ok: r.ok, data: data }; }); })
      .then(function(res) {
        if (res.ok) {
          currentUser = res.data.name;
          setScanStatus('Bienvenido, ' + res.data.name + '!', 'success');
          buzzerEvent(3);
          toast('Acceso concedido', 'success');
          setTimeout(function() {
            nav('dashboard');
            document.getElementById('user-name').textContent = res.data.name;
            document.getElementById('user-av').textContent   = res.data.name.charAt(0).toUpperCase();
          }, 800);
        } else {
          setScanStatus('Rostro no reconocido. Intenta de nuevo.', 'error');
          buzzerEvent(4);
          btn.disabled = false;
          btn.innerHTML = scanBtnHTML();
          toast(res.data.message || 'Rostro no reconocido', 'error');
        }
      })
      .catch(function(err) {
        buzzerEvent(4);
        setScanStatus('Error: ' + (err && err.message ? err.message : 'sin detalle'), 'error');
        btn.disabled = false;
        btn.innerHTML = scanBtnHTML();
        toast('ERR: ' + (err && err.message ? err.message : 'fetch failed'), 'error');
      });
  }

  function scanBtnHTML() {
    return '<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" style="display:inline;vertical-align:middle;margin-right:6px;"><path d="M1 12s4-8 11-8 11 8 11 8-4 8-11 8-11-8-11-8z"/><circle cx="12" cy="12" r="3"/></svg>Escanear Cara';
  }

  function retake() {
    capturedFile = null;
    document.getElementById('reg-file').value = '';
    document.getElementById('preview-wrap').style.display = 'none';
    document.getElementById('cam-reg').style.display = 'flex';
    document.getElementById('btn-cap').style.display = 'flex';
    document.getElementById('btn-retake').style.display = 'none';
    document.getElementById('btn-reg').disabled = true;
    document.getElementById('cap-tip').innerHTML = 'Presiona el area de arriba para tomar la foto';
    document.getElementById('st2').className = 'step-item active';
    document.getElementById('st3').className = 'step-item';
  }

  function registerPerson() {
    var name = document.getElementById('reg-name').value.trim();
    var role = document.getElementById('reg-role').value;
    if (!name)         { toast('Ingresa el nombre de la persona', 'error'); return; }
    if (!capturedFile) { toast('Captura una foto primero', 'error'); return; }
    showLoading('Registrando persona...');
    var formData = new FormData();
    formData.append('photo', capturedFile);
    formData.append('name', name);
    formData.append('role', role);
    fetch(BACKEND + '/api/auth/register-face', { method: 'POST', body: formData })
      .then(function(r) { return r.json().then(function(data) { return { ok: r.ok, data: data }; }); })
      .then(function(res) {
        hideLoading();
        if (res.ok) {
          document.getElementById('st3').className = 'step-item done';
          buzzerEvent(3);
          toast(name + ' registrado exitosamente', 'success');
          setTimeout(function() { nav(currentUser ? 'dashboard' : 'login'); }, 1600);
        } else {
          buzzerEvent(4);
          toast(res.data.message || 'Error al registrar', 'error');
        }
      })
      .catch(function(err) {
        hideLoading();
        buzzerEvent(4);
        toast('ERR: ' + (err && err.message ? err.message : 'fetch failed'), 'error');
      });
  }

  function resetReg() {
    capturedFile = null;
    document.getElementById('reg-name').value = '';
    document.getElementById('reg-role').value = 'USER';
    document.getElementById('reg-file').value = '';
    document.getElementById('preview-wrap').style.display = 'none';
    document.getElementById('cam-reg').style.display = 'flex';
    document.getElementById('btn-cap').style.display = 'flex';
    document.getElementById('btn-retake').style.display = 'none';
    document.getElementById('btn-reg').disabled = true;
    document.getElementById('cap-tip').innerHTML = 'Presiona el area de arriba para tomar la foto';
    document.getElementById('st1').className = 'step-item active';
    document.getElementById('st2').className = 'step-item';
    document.getElementById('st3').className = 'step-item';
  }

  function toggleDoor() {
    doorOpen = !doorOpen;
    refreshDoor();
    clearTimeout(autoCloseTimer);
    api('/api/control', { device: 'door', state: doorOpen })
      .then(function() {
        if (doorOpen) {
          toast('Puerta abierta, cerrara en 10s', 'success');
          autoCloseTimer = setTimeout(function() {
            doorOpen = false;
            refreshDoor();
            api('/api/control', { device: 'door', state: false });
          }, 10000);
        } else {
          toast('Puerta cerrada', 'info');
        }
      }).catch(function() {
        doorOpen = !doorOpen;
        refreshDoor();
        toast('Error al controlar la puerta', 'error');
      });
  }

  function refreshDoor() {
    var card = document.getElementById('door-card');
    var pill = document.getElementById('door-pill');
    var act  = document.getElementById('door-action');
    var icon = document.getElementById('door-icon');
    var hint = document.getElementById('door-hint');
    if (doorOpen) {
      card.className   = 'door-card open-state';
      pill.textContent = 'Abierta';
      pill.className   = 'status-pill pill-unlocked';
      act.innerHTML    = UNLOCK_SVG + ' Cerrar Puerta';
      act.className    = 'door-action close-btn';
      icon.innerHTML   = UNLOCK_SVG;
      hint.textContent = 'Cerrara automaticamente en 10s';
    } else {
      card.className   = 'door-card';
      pill.textContent = 'Cerrada';
      pill.className   = 'status-pill pill-locked';
      act.innerHTML    = LOCK_SVG + ' Abrir Puerta';
      act.className    = 'door-action open-btn';
      icon.innerHTML   = LOCK_SVG;
      hint.textContent = 'Toca para abrir';
    }
  }

  function toggle(id) {
    devState[id] = devState[id] ? 0 : 1;
    if (devState[id] && dimState[id] <= 0) dimState[id] = 100;
    refreshDev(id);
    refreshCounts();
    var payload = { device: id, state: !!devState[id], brightness: devState[id] ? dimState[id] : 0 };
    api('/api/control', payload)
      .catch(function() {
        devState[id] = devState[id] ? 0 : 1;
        refreshDev(id);
        refreshCounts();
        toast('Error al controlar ' + id, 'error');
      });
  }

  var dimTimers = {};

  function setDim(id, value) {
    value = parseInt(value);
    if (value > 0) {
      dimState[id] = value;
      devState[id] = 1;
    } else {
      devState[id] = 0;
    }
    refreshDev(id);
    refreshCounts();
    clearTimeout(dimTimers[id]);
    dimTimers[id] = setTimeout(function() {
      api('/api/control', { device: id, state: value > 0, brightness: value })
        .catch(function() { toast('Error al ajustar brillo', 'error'); });
    }, 180);
  }

  function refreshDev(id) {
    var el = document.getElementById('d-' + id);
    if (!el) return;
    if (devState[id]) el.classList.add('on');
    else              el.classList.remove('on');
    var slider = document.getElementById('s-' + id);
    var pct    = document.getElementById('v-' + id);
    var val    = devState[id] ? dimState[id] : 0;
    if (slider) slider.value = val;
    if (pct)    pct.textContent = val + '%';
  }

  function refreshCounts() {
    Object.keys(roomGroups).forEach(function(cntId) {
      var on = roomGroups[cntId].filter(function(d){ return devState[d]; }).length;
      var el = document.getElementById(cntId);
      if (el) el.textContent = on + (on === 1 ? ' encendido' : ' encendidos');
    });
  }

  function allOff() {
    Object.keys(devState).forEach(function(k){ devState[k] = 0; });
    Object.keys(devState).forEach(refreshDev);
    refreshCounts();
    buzzerEvent(5);
    api('/api/control', { device: 'all', state: false })
      .then(function() { toast('Todo apagado', 'info'); })
      .catch(function() { toast('Error al apagar dispositivos', 'error'); });
  }

  function loadStatus() {
    api('/api/status', null, 'GET').then(function(d) {
      if (d.devices) {
        Object.keys(d.devices).forEach(function(k) {
          if (devState.hasOwnProperty(k)) devState[k] = d.devices[k] ? 1 : 0;
        });
      }
      if (d.brightness) {
        Object.keys(d.brightness).forEach(function(k) {
          if (dimState.hasOwnProperty(k)) {
            var bri = d.brightness[k];
            dimState[k] = (bri !== undefined && bri > 0) ? bri : (devState[k] ? 100 : 0);
          }
        });
      }
      if (d.door !== undefined) doorOpen = !!d.door;
      Object.keys(devState).forEach(refreshDev);
      refreshCounts();
      refreshDoor();
    }).catch(function() {});
  }

  function logout() {
    clearInterval(statusInterval);
    statusInterval = null;
    currentUser    = null;
    loginFile      = null;
    doorOpen       = false;
    clearTimeout(autoCloseTimer);
    Object.keys(devState).forEach(function(k){ devState[k] = 0; });
    document.getElementById('btn-scan').disabled = true;
    document.getElementById('btn-scan').innerHTML = scanBtnHTML();
    document.getElementById('login-preview').style.display = 'none';
    document.getElementById('cam-placeholder').style.display = 'flex';
    document.getElementById('login-file').value = '';
    setScanStatus('Toma o selecciona una foto de tu rostro', '');
    nav('login');
  }

  function api(endpoint, body, method) {
    method = method || (body ? 'POST' : 'GET');
    var opts = { method: method, headers: { 'Content-Type': 'application/json' } };
    if (body) opts.body = JSON.stringify(body);
    return fetch(BACKEND + endpoint, opts).then(function(r) {
      if (!r.ok) throw new Error('HTTP ' + r.status);
      return r.json();
    });
  }

  function setScanStatus(msg, cls) {
    var el = document.getElementById('scan-status');
    el.textContent = msg;
    el.className   = 'scan-status' + (cls ? ' ' + cls : '');
  }

  var _toastT;
  function toast(msg, type) {
    var el = document.getElementById('toast');
    el.textContent = msg;
    el.className   = 'toast visible ' + (type || '');
    clearTimeout(_toastT);
    _toastT = setTimeout(function() { el.classList.remove('visible'); }, 3200);
  }

  function showLoading(msg) {
    document.getElementById('ov-text').textContent = msg || 'Procesando...';
    document.getElementById('overlay').classList.add('show');
  }

  function hideLoading() {
    document.getElementById('overlay').classList.remove('show');
  }
)rawliteral";

#endif