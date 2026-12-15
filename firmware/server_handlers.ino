void addCorsHeaders() {
  server.sendHeader("Access-Control-Allow-Origin",  "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

String buildPage() {
  String page = String(HTML_PAGE);
  if (WiFi.status() == WL_CONNECTED) {
    page.replace("{{#if_sta_ok}}",  "");     page.replace("{{/if_sta_ok}}",  "");
    page.replace("{{#if_sta_cfg}}", "<!--"); page.replace("{{/if_sta_cfg}}", "-->");
  } else {
    page.replace("{{#if_sta_ok}}",  "<!--"); page.replace("{{/if_sta_ok}}",  "-->");
    page.replace("{{#if_sta_cfg}}", "");     page.replace("{{/if_sta_cfg}}", "");
  }
  if (connectionResult == "fail") {
    page.replace("{{#if_fail}}", "");     page.replace("{{/if_fail}}", "");
  } else {
    page.replace("{{#if_fail}}", "<!--"); page.replace("{{/if_fail}}", "-->");
  }
  page.replace("{{IP}}",      assignedIP);
  page.replace("{{AP_SSID}}", String(AP_SSID_STR));
  page.replace("{{SSID}}",    savedSSID);
  return page;
}

String buildHome() {
  String page = F("<!DOCTYPE html><html lang=\"es\"><head>"
                  "<meta charset=\"UTF-8\">"
                  "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1.0,user-scalable=no\">"
                  "<title>Casa Inteligente</title><style>");
  page += FPSTR(HTML_HOME_CSS);
  page += F("</style></head><body>");
  page += FPSTR(HTML_HOME_BODY);
  page += F("<script>");
  page += FPSTR(HTML_HOME_JS);
  page += F("</script></body></html>");
  page.replace("{{BACKEND_URL}}", String(BACKEND_STR));
  return page;
}

void handleOptions()  { addCorsHeaders(); server.send(204); }
void handleRoot()     { addCorsHeaders(); server.send(200, "text/html", buildPage()); connectionResult = ""; }
void handleHome()     { addCorsHeaders(); server.send(200, "text/html", buildHome()); }

void handleConnect() {
  addCorsHeaders();
  pendingSSID      = server.arg("ssid");
  pendingPass      = server.arg("password");
  pendingConnect   = true;
  connectionResult = "";
  String page = R"rawliteral(
<!DOCTYPE html><html lang="es"><head><meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1.0">
<title>Conectando...</title>
<style>
*{box-sizing:border-box;margin:0;padding:0}
body{font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',sans-serif;background:#0f172a;min-height:100vh;display:flex;align-items:center;justify-content:center}
.card{background:#1e293b;border-radius:20px;padding:40px 32px;width:100%;max-width:380px;border:1px solid #334155;text-align:center}
.spinner{width:48px;height:48px;border:3px solid #334155;border-top-color:#3b82f6;border-radius:50%;animation:spin .8s linear infinite;margin:0 auto 24px}
@keyframes spin{to{transform:rotate(360deg)}}
h2{color:#f1f5f9;font-size:18px;font-weight:600;margin-bottom:8px}
.note{margin-top:14px;font-size:11px;color:#475569;line-height:1.7}
</style></head><body>
<div class="card"><div class="spinner"></div><h2>Conectando...</h2>
<p class="note">El WiFi del ESP32 puede desaparecer unos segundos.<br>Esta pagina se reconectara automaticamente.</p></div>
<script>
function poll(){fetch('/check',{cache:'no-store'}).then(function(r){return r.text();}).then(function(t){if(t==='done'){window.location.replace('/');}else{setTimeout(poll,1500);}}).catch(function(){setTimeout(poll,2000);});}
setTimeout(poll,4000);
</script></body></html>
  )rawliteral";
  server.send(200, "text/html", page);
}

void handleCheck() {
  addCorsHeaders();
  if (!staConnecting && !pendingConnect) server.send(200, "text/plain", "done");
  else                                   server.send(200, "text/plain", "wait");
}

void handleDisconnect() {
  addCorsHeaders();
  savedSSID = ""; savedPass = "";
  prefs.begin("wifi", false);
  prefs.clear();
  prefs.end();
  natEnabled = false; natPending = false; wifiSavePending = false;
  assignedIP = ""; connectionResult = "";
  WiFi.setAutoReconnect(false);
  WiFi.disconnect(true);
  server.sendHeader("Location", "/");
  server.send(302, "text/plain", "");
}

void handleGetClapConfig() {
  addCorsHeaders();
  String t1 = "none", t2 = "none", t3 = "none";
  if (xSemaphoreTake(clapMutex, pdMS_TO_TICKS(50)) == pdTRUE) {
    t1 = clapConfigs[0].target;
    t2 = clapConfigs[1].target;
    t3 = clapConfigs[2].target;
    xSemaphoreGive(clapMutex);
  }
  String json = "{\"configs\":["
    "{\"count\":1,\"target\":\"" + t1 + "\"},"
    "{\"count\":2,\"target\":\"" + t2 + "\"},"
    "{\"count\":3,\"target\":\"" + t3 + "\"}"
    "]}";
  server.send(200, "application/json", json);
}

bool isValidClapTarget(const String& target) {
  if (target == "none" || target == "door") return true;
  for (int i = 0; i < NUM_DIM; i++) {
    if (target == dimmable[i].id) return true;
  }
  for (int i = 0; i < NUM_DIG; i++) {
    if (target == digital_devs[i].id) return true;
  }
  return false;
}

void handleSetClapConfig() {
  addCorsHeaders();
  Serial.println(">> POST clap-config recibido");
  if (server.hasArg("plain")) {
    Serial.print(">> Body: ");
    Serial.println(server.arg("plain"));
    StaticJsonDocument<256> doc;
    if (!deserializeJson(doc, server.arg("plain"))) {
      JsonArray arr = doc["configs"].as<JsonArray>();
      prefs.begin("clap", false);
      if (xSemaphoreTake(clapMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        for (JsonObject cfg : arr) {
          int    count  = cfg["count"]  | 0;
          String target = cfg["target"] | String("none");
          if (count >= 1 && count <= 3 && isValidClapTarget(target)) {
            clapConfigs[count - 1].target = target;
            String key = "target" + String(count);
            prefs.putString(key.c_str(), target.c_str());
            Serial.print(">> Guardado: "); Serial.print(count); Serial.print(" -> "); Serial.println(target);
          }
        }
        xSemaphoreGive(clapMutex);
      }
      prefs.end();
      server.send(200, "application/json", "{\"ok\":true}");
      return;
    } else {
      Serial.println(">> Error al parsear JSON");
    }
  } else {
    Serial.println(">> Sin body en el request");
  }
  server.send(400, "application/json", "{\"ok\":false}");
}

void handleBuzzerEndpoint() {
  addCorsHeaders();
  if (server.hasArg("plain")) {
    StaticJsonDocument<64> doc;
    if (!deserializeJson(doc, server.arg("plain"))) {
      int pattern = doc["pattern"] | 0;
      if (pattern > 0) xQueueSend(buzzerQueue, &pattern, 0);
      server.send(200, "application/json", "{\"ok\":true}");
      return;
    }
  }
  server.send(400, "application/json", "{\"ok\":false}");
}