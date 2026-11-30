#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>

const int BUTTON_PIN = 13;
const int LED_PIN    = 4;

WebServer server(80);
Preferences prefs;

String savedSsid, savedPass;
bool setupMode = false;
unsigned long lastBlink = 0;

String clean(String s) {
  s.replace("&", "&amp;");
  s.replace("<", "&lt;");
  s.replace(">", "&gt;");
  s.replace("\"", "&quot;");
  s.replace("'", "&#39;");
  return s;
}

void handleRoot() {
  String h = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width,initial-scale=1'>";
  h += "<title>Wi-Fi Setup</title><style>body{font-family:sans-serif;max-width:420px;margin:30px auto;padding:0 16px}";
  h += "input{width:100%;padding:10px;margin:6px 0 14px;font-size:18px;box-sizing:border-box}";
  h += "button{padding:12px 30px;font-size:18px;background:#1f5e3a;color:#fff;border:0;border-radius:8px}</style></head><body>";
  h += "<h1>Wi-Fi Setup</h1><form action='/save' method='post'>";
  h += "<label>Network name</label><input name='ssid' maxlength='32'>";
  h += "<label>Password</label><input name='pass' type='password' maxlength='63'>";
  h += "<button type='submit'>Save and restart</button></form></body></html>";
  server.send(200, "text/html", h);
}

void handleSave() {
  String ssid = server.arg("ssid");
  String pass = server.arg("pass");
  ssid.trim();
  if (ssid.length() == 0) {
    server.send(400, "text/plain", "Please type a network name.");
    return;
  }
  prefs.putString("ssid", ssid);
  prefs.putString("pass", pass);
  server.send(200, "text/html", "<h1>Saved.</h1><p>The board is restarting and will join <b>" + clean(ssid) + "</b>.</p>");
  delay(1500);
  ESP.restart();
}

void startSetupMode() {
  setupMode = true;
  WiFi.mode(WIFI_AP);
  WiFi.softAP("ESP32-Setup");            // open network, for set-up only
  Serial.print("Set-up mode. Join ESP32-Setup, then open http://");
  Serial.println(WiFi.softAPIP());
  server.on("/", handleRoot);
  server.on("/save", HTTP_POST, handleSave);
  server.begin();
}

bool joinSavedNetwork() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(savedSsid.c_str(), savedPass.c_str());
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - start > 15000) return false;
    delay(250);
  }
  return true;
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  prefs.begin("wifi", false);

  if (digitalRead(BUTTON_PIN) == LOW) {            // button held at start-up
    delay(2000);
    if (digitalRead(BUTTON_PIN) == LOW) {
      prefs.clear();
      Serial.println("Saved network erased.");
    }
  }

  savedSsid = prefs.getString("ssid", "");
  savedPass = prefs.getString("pass", "");

  if (savedSsid.length() == 0 || !joinSavedNetwork()) {
    startSetupMode();
  } else {
    digitalWrite(LED_PIN, HIGH);
    Serial.print("Connected. Address: http://");
    Serial.println(WiFi.localIP());
  }
}

void loop() {
  if (setupMode) {
    server.handleClient();
    if (millis() - lastBlink > 150) {              // fast blink = set-up mode
      lastBlink = millis();
      digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    }
  }
  // When connected, your own project code would go here.
}
