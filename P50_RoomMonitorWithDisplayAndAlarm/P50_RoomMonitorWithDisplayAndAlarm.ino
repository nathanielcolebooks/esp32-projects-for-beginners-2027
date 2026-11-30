#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const float LIMIT_C        = 30.0;     // alarm above this temperature
const float LIMIT_HUMIDITY = 75.0;     // alarm above this humidity

const int BUZZER_PIN = 25;
const int BUTTON_PIN = 13;
const unsigned long SILENCE_MS = 10UL * 60UL * 1000UL;

Adafruit_BME280 bme;
Adafruit_SSD1306 display(128, 64, &Wire, -1);
WebServer server(80);

float temperature = 0, humidity = 0, pressure = 0;
bool alarmCondition = false;
unsigned long silencedUntil = 0;
bool silenced = false;
unsigned long lastRead = 0, lastDraw = 0, lastBeep = 0;
bool beepOn = false;
bool lastButton = HIGH;
unsigned long lastButtonChange = 0;

const char PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html><html><head>
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Room Monitor</title>
<style>
body{font-family:sans-serif;text-align:center;margin-top:30px}
.card{display:inline-block;margin:10px;padding:16px 24px;border-radius:12px;background:#eef3ee}
.num{font-size:40px;font-weight:bold;color:#1f5e3a}
.alarm{background:#9b1c2a;color:#fff;padding:10px;border-radius:8px;display:none}
</style></head><body>
<h1>Room Monitor</h1>
<div id="a" class="alarm">ALARM: out of range</div>
<div class="card"><div class="num" id="t">--</div>temperature &deg;C</div>
<div class="card"><div class="num" id="h">--</div>humidity %</div>
<div class="card"><div class="num" id="p">--</div>pressure hPa</div>
<script>
function update() {
  fetch('/data').then(r => r.json()).then(d => {
    document.getElementById('t').textContent = d.t.toFixed(1);
    document.getElementById('h').textContent = d.h.toFixed(0);
    document.getElementById('p').textContent = d.p.toFixed(0);
    document.getElementById('a').style.display = d.alarm ? 'block' : 'none';
  }).catch(e => console.log(e));
}
update();
setInterval(update, 2000);
</script></body></html>
)HTML";

void handleRoot() { server.send(200, "text/html", PAGE); }

void handleData() {
  String json = "{\"t\":" + String(temperature, 1) + ",\"h\":" + String(humidity, 0) +
                ",\"p\":" + String(pressure, 0) + ",\"alarm\":" + String(alarmCondition ? "true" : "false") + "}";
  server.send(200, "application/json", json);
}

void readSensors() {
  temperature = bme.readTemperature();
  humidity    = bme.readHumidity();
  pressure    = bme.readPressure() / 100.0F;
  alarmCondition = (temperature > LIMIT_C) || (humidity > LIMIT_HUMIDITY);
}

void draw() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print(temperature, 1);
  display.print(" C");
  display.setCursor(0, 20);
  display.print(humidity, 0);
  display.print(" %");
  display.setTextSize(1);
  display.setCursor(0, 44);
  if (alarmCondition) display.print(silenced ? "ALARM (silenced)" : "ALARM!");
  else display.print("All normal");
  display.setCursor(0, 56);
  display.print(WiFi.status() == WL_CONNECTED ? "Wi-Fi OK" : "Wi-Fi off");
  display.display();
}

void updateBuzzer() {
  if (silenced && millis() > silencedUntil) silenced = false;

  if (alarmCondition && !silenced) {
    if (millis() - lastBeep >= 400) {          // beep 400 ms on, 400 ms off
      lastBeep = millis();
      beepOn = !beepOn;
      ledcWriteTone(BUZZER_PIN, beepOn ? 2000 : 0);
    }
  } else {
    beepOn = false;
    ledcWriteTone(BUZZER_PIN, 0);
  }
}

void checkButton() {
  bool b = digitalRead(BUTTON_PIN);
  if (b != lastButton && millis() - lastButtonChange > 30) {
    lastButtonChange = millis();
    lastButton = b;
    if (b == LOW && alarmCondition) {
      silenced = true;
      silencedUntil = millis() + SILENCE_MS;
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  ledcAttach(BUZZER_PIN, 2000, 8);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found.");
    while (true) delay(1000);
  }
  if (!bme.begin(0x76)) {
    Serial.println("BME280 not found.");
    while (true) delay(1000);
  }
  readSensors();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  server.on("/", handleRoot);
  server.on("/data", handleData);
}

void loop() {
  unsigned long now = millis();
  static bool serverStarted = false;
  if (!serverStarted && WiFi.status() == WL_CONNECTED) {
    serverStarted = true;                // start the web server once Wi-Fi is up
    server.begin();
    Serial.print("Open: http://");
    Serial.println(WiFi.localIP());
  }

  if (now - lastRead >= 2000) { lastRead = now; readSensors(); }
  if (now - lastDraw >= 500)  { lastDraw = now; draw(); }

  checkButton();
  updateBuzzer();
  if (serverStarted) server.handleClient();
}
