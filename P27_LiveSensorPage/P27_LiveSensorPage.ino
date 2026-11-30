#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

Adafruit_BME280 bme;
WebServer server(80);

const char PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html><html><head>
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Room Monitor</title>
<style>
body{font-family:sans-serif;text-align:center;margin-top:30px}
.card{display:inline-block;margin:10px;padding:18px 26px;border-radius:12px;background:#eef3ee}
.num{font-size:42px;font-weight:bold;color:#1f5e3a}
</style></head><body>
<h1>Room Monitor</h1>
<div class="card"><div class="num" id="t">--</div>temperature &deg;C</div>
<div class="card"><div class="num" id="h">--</div>humidity %</div>
<div class="card"><div class="num" id="p">--</div>pressure hPa</div>
<script>
function update() {
  fetch('/data').then(r => r.json()).then(d => {
    document.getElementById('t').textContent = d.t.toFixed(1);
    document.getElementById('h').textContent = d.h.toFixed(0);
    document.getElementById('p').textContent = d.p.toFixed(0);
  }).catch(e => console.log(e));
}
update();
setInterval(update, 2000);
</script></body></html>
)HTML";

void handleRoot() {
  server.send(200, "text/html", PAGE);
}

void handleData() {
  float t = bme.readTemperature();
  float h = bme.readHumidity();
  float p = bme.readPressure() / 100.0F;
  String json = "{\"t\":" + String(t, 1) + ",\"h\":" + String(h, 0) + ",\"p\":" + String(p, 0) + "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  if (!bme.begin(0x76)) {
    Serial.println("BME280 not found. Try address 0x77 or run the I2C scanner.");
    while (true) delay(1000);
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.print("Open: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
}

void loop() {
  server.handleClient();
}
