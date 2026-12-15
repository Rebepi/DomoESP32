void enableNAT() {
  esp_netif_t* ap_netif = esp_netif_get_handle_from_ifkey("WIFI_AP_DEF");
  if (ap_netif) {
    esp_netif_dhcps_stop(ap_netif);
    esp_netif_dns_info_t dns;
    IP_ADDR4(&dns.ip, 8, 8, 8, 8);
    esp_netif_set_dns_info(ap_netif, ESP_NETIF_DNS_MAIN, &dns);
    uint8_t dns_offer = 1;
    esp_netif_dhcps_option(ap_netif, ESP_NETIF_OP_SET, ESP_NETIF_DOMAIN_NAME_SERVER, &dns_offer, sizeof(dns_offer));
    esp_netif_dhcps_start(ap_netif);
    esp_netif_napt_enable(ap_netif);
  }
  natEnabled = true;
  natPending = false;
  Serial.println(">> NAT habilitado");
}

void onWiFiEvent(WiFiEvent_t event, WiFiEventInfo_t info) {
  if (event == ARDUINO_EVENT_WIFI_STA_CONNECTED) {
    esp_wifi_set_ps(WIFI_PS_NONE);
    WiFi.setAutoReconnect(true);
    Serial.println(">> WiFi STA conectado");
  }
  if (event == ARDUINO_EVENT_WIFI_STA_GOT_IP) {
    assignedIP       = WiFi.localIP().toString();
    staConnecting    = false;
    connectionResult = "success";
    natPending       = true;
    wifiSavePending  = true;
    Serial.print(">> IP obtenida: ");
    Serial.println(assignedIP);
    int pat = 9;
    xQueueSend(buzzerQueue, &pat, 0);
  }
  if (event == ARDUINO_EVENT_WIFI_STA_DISCONNECTED) {
    natEnabled = false;
    natPending = false;
    Serial.println(">> WiFi STA desconectado");
    if (staConnecting && millis() - staStartTime > 15000) {
      staConnecting    = false;
      connectionResult = "fail";
      lastReconnect    = millis();
    }
  }
}

void startSTAConnection(const String& ssid, const String& pass) {
  Serial.print(">> Conectando a: ");
  Serial.println(ssid);
  WiFi.disconnect(false);
  delay(100);
  WiFi.begin(ssid.c_str(), pass.c_str());
  savedSSID     = ssid;
  savedPass     = pass;
  staConnecting = true;
  staStartTime  = millis();
  lastReconnect = millis();
}

void handleSTAConnection() {
  if (!staConnecting) return;
  if (millis() - staStartTime > 15000) {
    staConnecting    = false;
    connectionResult = "fail";
    WiFi.disconnect(false);
    lastReconnect    = millis();
    Serial.println(">> Timeout de conexion WiFi");
  }
}