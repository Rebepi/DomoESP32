#ifndef HTML_HOME_CSS_H
#define HTML_HOME_CSS_H

const char HTML_HOME_CSS[] PROGMEM = R"rawliteral(
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body {
    font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', sans-serif;
    background: #0f172a; min-height: 100vh; color: #f1f5f9;
    -webkit-tap-highlight-color: transparent;
  }
  .view { display: none; min-height: 100vh; flex-direction: column; }
  .view.active { display: flex; }
  #view-login { align-items: center; justify-content: center; padding: 24px 16px; }
  .login-card {
    background: #1e293b; border: 1px solid #334155; border-radius: 24px;
    padding: 32px 20px; width: 100%; max-width: 360px; text-align: center;
  }
  .brand { display: flex; align-items: center; justify-content: center; gap: 10px; margin-bottom: 28px; }
  .brand-icon {
    width: 44px; height: 44px;
    background: linear-gradient(135deg, #3b82f6, #6366f1);
    border-radius: 13px; display: flex; align-items: center; justify-content: center;
    flex-shrink: 0;
  }
  .brand-name { font-size: 19px; font-weight: 700; }
  .cam-circle {
    position: relative; width: 160px; height: 160px;
    margin: 0 auto 20px; border-radius: 50%;
    background: #0f172a; overflow: hidden; border: 3px solid #3b82f6;
  }
  .cam-circle img { width: 100%; height: 100%; object-fit: cover; border-radius: 50%; display: none; }
  .cam-placeholder {
    display: flex; flex-direction: column; align-items: center;
    justify-content: center; height: 100%; gap: 8px; color: #475569;
  }
  .cam-placeholder span { font-size: 11px; }
  .scan-status { font-size: 13px; color: #64748b; margin-bottom: 16px; min-height: 20px; transition: color .3s; }
  .scan-status.scanning { color: #3b82f6; }
  .scan-status.success  { color: #22c55e; }
  .scan-status.error    { color: #ef4444; }
  .btn {
    display: flex; align-items: center; justify-content: center; gap: 8px;
    width: 100%; padding: 13px 16px; border-radius: 12px;
    font-size: 14px; font-weight: 600; cursor: pointer; border: none;
    transition: all .18s; text-align: center; text-decoration: none;
  }
  .btn + .btn { margin-top: 10px; }
  .btn:active { transform: scale(.97); }
  .btn:disabled { opacity: .45; cursor: not-allowed; transform: none !important; }
  .btn-primary   { background: linear-gradient(135deg,#3b82f6,#6366f1); color: white; }
  .btn-secondary { background: transparent; color: #94a3b8; border: 1px solid #334155; }
  .btn-danger    { background: rgba(239,68,68,.12); color: #ef4444; border: 1px solid rgba(239,68,68,.3); }
  .btn-success   { background: linear-gradient(135deg,#22c55e,#16a34a); color: white; }
  .btn-ghost     { background: transparent; color: #475569; border: none; font-size: 12px; padding: 8px; }
  .btn-primary:hover:not(:disabled)   { filter: brightness(1.1); }
  .btn-secondary:hover:not(:disabled) { background: #1e293b; color: #e2e8f0; }
  #view-dashboard { flex-direction: column; }
  .dash-header {
    background: #1e293b; border-bottom: 1px solid #334155;
    padding: 12px 16px; display: flex; align-items: center;
    justify-content: space-between; position: sticky; top: 0; z-index: 20;
  }
  .dash-left { display: flex; align-items: center; gap: 10px; min-width: 0; }
  .dash-right { display: flex; align-items: center; gap: 6px; flex-shrink: 0; }
  .avatar {
    width: 36px; height: 36px; flex-shrink: 0;
    background: linear-gradient(135deg,#3b82f6,#6366f1);
    border-radius: 50%; display: flex; align-items: center;
    justify-content: center; font-size: 14px; font-weight: 700;
  }
  .greet-sub  { font-size: 10px; color: #64748b; line-height: 1; }
  .greet-name { font-size: 14px; font-weight: 600; line-height: 1.4; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; max-width: 140px; }
  .logout-btn {
    background: none; border: 1px solid #334155; color: #64748b;
    padding: 6px 10px; border-radius: 8px; font-size: 12px; cursor: pointer; transition: all .2s;
    white-space: nowrap;
  }
  .logout-btn:hover { background: #334155; color: #f1f5f9; }
  .voice-btn {
    background: none; border: 1px solid #334155; color: #64748b;
    padding: 7px 9px; border-radius: 8px; cursor: pointer; transition: all .2s;
    display: flex; align-items: center; justify-content: center; flex-shrink: 0;
    text-decoration: none;
  }
  .voice-btn:hover { background: #334155; color: #f1f5f9; }
  .dash-body {
    flex: 1; overflow-y: auto; padding: 16px;
    width: 100%; max-width: 480px; margin: 0 auto;
  }
  .door-card {
    background: #1e293b; border: 1px solid #334155;
    border-radius: 20px; padding: 18px; margin-bottom: 14px; transition: all .3s;
  }
  .door-card.open-state {
    border-color: rgba(34,197,94,.45);
    background: linear-gradient(135deg,#052e16 0%,#1e293b 65%);
  }
  .door-top { display: flex; align-items: center; justify-content: space-between; margin-bottom: 14px; }
  .door-info { display: flex; align-items: center; gap: 10px; }
  .door-icon {
    width: 42px; height: 42px; border-radius: 12px; flex-shrink: 0;
    display: flex; align-items: center; justify-content: center;
    background: rgba(239,68,68,.12); color: #ef4444; transition: all .3s;
  }
  .door-card.open-state .door-icon { background: rgba(34,197,94,.15); color: #22c55e; }
  .door-name { font-size: 14px; font-weight: 600; }
  .door-hint { font-size: 11px; color: #64748b; margin-top: 2px; }
  .status-pill {
    padding: 4px 10px; border-radius: 20px; font-size: 11px; font-weight: 700;
    border: 1px solid; transition: all .3s; white-space: nowrap;
  }
  .pill-locked   { background: rgba(239,68,68,.12); color: #ef4444; border-color: rgba(239,68,68,.3); }
  .pill-unlocked { background: rgba(34,197,94,.12); color: #22c55e; border-color: rgba(34,197,94,.3); }
  .door-action {
    width: 100%; padding: 13px; border-radius: 12px; font-size: 14px;
    font-weight: 700; cursor: pointer; border: none;
    display: flex; align-items: center; justify-content: center; gap: 8px; transition: all .2s;
  }
  .door-action:active { transform: scale(.98); }
  .door-action.open-btn  { background: linear-gradient(135deg,#22c55e,#16a34a); color: white; }
  .door-action.close-btn { background: rgba(239,68,68,.12); color: #ef4444; border: 1px solid rgba(239,68,68,.3); }
  .room-section {
    background: #1e293b; border: 1px solid #334155;
    border-radius: 20px; padding: 16px; margin-bottom: 14px;
  }
  .room-top { display: flex; align-items: center; justify-content: space-between; margin-bottom: 12px; }
  .room-label { font-size: 13px; font-weight: 600; color: #cbd5e1; }
  .on-count {
    font-size: 11px; color: #64748b; background: #0f172a;
    padding: 3px 8px; border-radius: 20px; border: 1px solid #334155; white-space: nowrap;
  }
  .device-grid {
    display: grid;
    grid-template-columns: repeat(2, 1fr);
    gap: 8px;
  }
  @media (max-width: 320px) { .device-grid { grid-template-columns: 1fr; } }
  .dev {
    background: #0f172a; border: 1px solid #334155; border-radius: 12px;
    padding: 10px; transition: all .18s; user-select: none; min-width: 0;
  }
  .dev.on { background: #0c1e3a; border-color: rgba(59,130,246,.6); }
  .dev-top {
    display: flex; align-items: center; justify-content: space-between;
    cursor: pointer; margin-bottom: 2px; gap: 6px;
  }
  .dev-top:active { opacity: .7; }
  .dev-name { font-size: 11px; color: #64748b; font-weight: 500; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
  .dev.on .dev-name { color: #93c5fd; }
  .toggle { width: 32px; height: 18px; background: #334155; border-radius: 9px; position: relative; transition: background .2s; flex-shrink: 0; }
  .toggle::after {
    content:''; position: absolute; width: 12px; height: 12px;
    background: white; border-radius: 50%; top: 3px; left: 3px; transition: transform .2s;
  }
  .dev.on .toggle        { background: #3b82f6; }
  .dev.on .toggle::after { transform: translateX(14px); }
  .dim-wrap {
    display: flex; align-items: center; gap: 4px;
    margin-top: 7px; padding-top: 7px; border-top: 1px solid #1e293b;
  }
  .dim-slider {
    flex: 1; -webkit-appearance: none; height: 4px; min-width: 0;
    border-radius: 2px; background: #334155; outline: none; cursor: pointer;
  }
  .dim-slider::-webkit-slider-thumb {
    -webkit-appearance: none; width: 14px; height: 14px;
    border-radius: 50%; background: #475569; cursor: pointer; transition: background .2s;
  }
  .dev.on .dim-slider::-webkit-slider-thumb { background: #3b82f6; }
  .dim-pct { font-size: 10px; color: #475569; min-width: 26px; text-align: right; flex-shrink: 0; }
  .dev.on .dim-pct { color: #93c5fd; }
  .dash-actions { display: flex; flex-direction: column; gap: 10px; margin-top: 6px; padding-bottom: 24px; }
  .field-label {
    display: block; font-size: 11px; font-weight: 700; color: #64748b;
    text-transform: uppercase; letter-spacing: .07em; margin-bottom: 6px;
  }
  .field-select {
    width: 100%; padding: 10px 12px; background: #0f172a;
    border: 1.5px solid #334155; border-radius: 12px;
    color: #f1f5f9; font-size: 13px; outline: none; transition: border-color .2s;
    -webkit-appearance: none;
  }
  .field-select:focus { border-color: #3b82f6; }
  .clap-row {
    display: grid; grid-template-columns: 90px 1fr; gap: 8px;
    align-items: center; margin-bottom: 8px;
  }
  .clap-badge {
    font-size: 11px; font-weight: 700; color: #64748b;
    background: #0f172a; padding: 8px 6px; border-radius: 10px;
    border: 1px solid #334155; text-align: center; line-height: 1.3;
  }
  #view-register { flex-direction: column; }
  .reg-header {
    background: #1e293b; border-bottom: 1px solid #334155;
    padding: 14px 16px; display: flex; align-items: center; gap: 12px;
    position: sticky; top: 0; z-index: 20;
  }
  .back-btn {
    width: 36px; height: 36px; background: #0f172a; border: 1px solid #334155;
    border-radius: 10px; display: flex; align-items: center; justify-content: center;
    cursor: pointer; color: #94a3b8; flex-shrink: 0; transition: all .2s;
  }
  .back-btn:hover { background: #334155; }
  .reg-title-text { font-size: 15px; font-weight: 600; }
  .reg-body { flex: 1; overflow-y: auto; padding: 20px 16px; max-width: 480px; width: 100%; margin: 0 auto; }
  .steps { display: flex; align-items: center; margin-bottom: 24px; }
  .step-item { display: flex; align-items: center; gap: 6px; font-size: 12px; color: #475569; }
  .step-item.active { color: #3b82f6; }
  .step-item.done   { color: #22c55e; }
  .step-num {
    width: 24px; height: 24px; border-radius: 50%; border: 1.5px solid #334155;
    background: #1e293b; display: flex; align-items: center;
    justify-content: center; font-size: 11px; font-weight: 700; flex-shrink: 0;
  }
  .step-item.active .step-num { background: #3b82f6; border-color: #3b82f6; color: white; }
  .step-item.done   .step-num { background: #22c55e; border-color: #22c55e; color: white; }
  .step-line { flex: 1; height: 1px; background: #334155; margin: 0 6px; }
  .field { margin-bottom: 18px; }
  .field .field-label { margin-bottom: 8px; }
  .field-input {
    width: 100%; padding: 12px 14px; background: #1e293b;
    border: 1.5px solid #334155; border-radius: 12px;
    color: #f1f5f9; font-size: 14px; outline: none; transition: border-color .2s;
    -webkit-appearance: none;
  }
  .field-input::placeholder { color: #475569; }
  .field-input:focus { border-color: #3b82f6; }
  .cam-reg {
    position: relative; width: 100%; aspect-ratio: 4/3;
    border-radius: 16px; background: #0f172a;
    border: 1.5px dashed #334155; margin-bottom: 12px;
    display: flex; align-items: center; justify-content: center;
    flex-direction: column; gap: 10px; color: #475569; cursor: pointer; transition: border-color .2s;
  }
  .cam-reg:hover { border-color: #3b82f6; }
  .cam-reg span { font-size: 12px; }
  .preview-wrap {
    display: none; width: 100%; aspect-ratio: 4/3;
    border-radius: 16px; overflow: hidden;
    border: 2px solid #22c55e; margin-bottom: 12px;
  }
  .preview-wrap img { width: 100%; height: 100%; object-fit: cover; }
  .cap-tip { font-size: 12px; color: #64748b; text-align: center; margin-bottom: 16px; }
  .btn-row { display: flex; gap: 10px; margin-bottom: 12px; }
  .btn-row .btn { flex: 1; margin: 0; }
  .toast {
    position: fixed; bottom: 24px; left: 50%;
    transform: translateX(-50%) translateY(80px);
    background: #1e293b; border: 1px solid #334155;
    border-radius: 12px; padding: 10px 18px; font-size: 13px; font-weight: 500;
    transition: transform .3s cubic-bezier(.34,1.56,.64,1); z-index: 200;
    white-space: nowrap; max-width: 88vw; pointer-events: none;
    box-shadow: 0 8px 32px rgba(0,0,0,.4);
  }
  .toast.visible { transform: translateX(-50%) translateY(0); }
  .toast.success { border-color: rgba(34,197,94,.5);  color: #22c55e; }
  .toast.error   { border-color: rgba(239,68,68,.5);  color: #ef4444; }
  .toast.info    { border-color: rgba(59,130,246,.5); color: #60a5fa; }
  .overlay {
    position: fixed; inset: 0; background: rgba(15,23,42,.88);
    display: none; flex-direction: column;
    align-items: center; justify-content: center; gap: 16px; z-index: 100;
  }
  .overlay.show { display: flex; }
  .ov-spinner {
    width: 52px; height: 52px; border: 3px solid #334155;
    border-top-color: #3b82f6; border-radius: 50%; animation: spin .8s linear infinite;
  }
  .ov-text { color: #94a3b8; font-size: 14px; }
  @keyframes spin { to { transform: rotate(360deg); } }
  .wifi-link-row { margin-top: 18px; padding-top: 14px; border-top: 1px solid #1e293b; }
)rawliteral";

#endif