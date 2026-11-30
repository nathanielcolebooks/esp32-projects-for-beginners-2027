#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const int LED_PIN = 4;

WebServer server(80);
Preferences prefs;

String deviceName = "My ESP32";
int blinkMs = 500;

unsigned long lastBlink = 0;
bool ledState = false;

// Replace characters that could break the page.
String clean(String s) {
  s.replace("&", "&amp;");
  s.replace("<", "&lt;");
  s.replace(">", "&gt;");
  s.replace("\"", "&quot;");
  s.replace("'", "&#39;");
  return s;
}

String buildPage() {
  String h = "<!DOCTYPE html><html><head>";
  h += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  h += "<title>Settings</title><style>body{font-family:sans-serif;max-width:420px;margin:30px auto;padding:0 16px}";
  h += "input{width:100%;padding:10px;margin:6px 0 14px;font-size:18px;box-sizing:border-box}";
  h += "button{padding:12px 30px;font-size:18px;background:#1f5e3a;color:#fff;border:0;border-radius:8px}</style></head><body>";
  h += "<h1>" + clean(deviceName) + "</h1>";
  h += "<p>Blink delay: <b>" + String(blinkMs) + " ms</b></p>";
  h += "<form action='/save' method='get'>";
  h += "<label>Device name</label><input name='name' maxlength='20' value='" + clean(deviceName) + "'>";
  h += "<label>Blink delay (100 to 2000 ms)</label><input name='ms' type='number' min='100' max='2000' value='" + String(blinkMs) + "'>";
  h += "<button type='submit'>Save</button></form></body></html>";
  return h;
}

void handleRoot() {
  server.send(200, "text/html", buildPage());
}

void handleSave() {
  if (server.hasArg("name")) {
    String n = server.arg("name");
    n.trim();
    if (n.length() > 0 && n.length() <= 20) deviceName = n;
  }
  if (server.hasArg("ms")) {
    int v = server.arg("ms").toInt();
    blinkMs = constrain(v, 100, 2000);     // keep inside the safe range
  }
  prefs.putString("name", deviceName);
  prefs.putInt("blinkMs", blinkMs);
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  prefs.begin("settings", false);
  deviceName = prefs.getString("name", "My ESP32");
  blinkMs = prefs.getInt("blinkMs", 500);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.print("Open: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/save", handleSave);
  server.begin();
}

void loop() {
  server.handleClient();

  if (millis() - lastBlink >= (unsigned long)blinkMs) {
    lastBlink = millis();
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
  }
}
