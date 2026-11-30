#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const int LED_PIN = 4;
const int PWM_FREQ = 5000;
const int PWM_BITS = 8;                 // 0 to 255

int percent = 0;
WebServer server(80);

const char PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html><html><head>
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Dimmer</title>
<style>
body{font-family:sans-serif;text-align:center;margin-top:40px}
input{width:80%;height:40px}
.big{font-size:56px;font-weight:bold;color:#1f5e3a}
</style></head><body>
<h1>Dimmer</h1>
<div class="big"><span id="v">0</span>%</div>
<input type="range" min="0" max="100" value="0" id="s">
<script>
const s = document.getElementById('s');
const v = document.getElementById('v');
let busy = false;
s.addEventListener('input', () => {
  v.textContent = s.value;
  if (busy) return;
  busy = true;
  fetch('/set?v=' + s.value).finally(() => { busy = false; });
});
s.addEventListener('change', () => { fetch('/set?v=' + s.value); });
fetch('/get').then(r => r.text()).then(t => { s.value = t; v.textContent = t; });
</script></body></html>
)HTML";

void applyBrightness() {
  int duty = map(percent, 0, 100, 0, 255);
  ledcWrite(LED_PIN, duty);
}

void handleRoot() { server.send(200, "text/html", PAGE); }

void handleSet() {
  if (server.hasArg("v")) {
    percent = constrain(server.arg("v").toInt(), 0, 100);
    applyBrightness();
  }
  server.send(200, "text/plain", String(percent));
}

void handleGet() { server.send(200, "text/plain", String(percent)); }

void setup() {
  Serial.begin(115200);
  ledcAttach(LED_PIN, PWM_FREQ, PWM_BITS);
  applyBrightness();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.print("Open: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.on("/get", handleGet);
  server.begin();
}

void loop() {
  server.handleClient();
}
