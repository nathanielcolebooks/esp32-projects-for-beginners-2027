#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const int LED_PIN = 4;
bool ledOn = false;

WebServer server(80);

String buildPage() {
  String h = "<!DOCTYPE html><html><head>";
  h += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  h += "<title>ESP32 Switch</title><style>";
  h += "body{font-family:sans-serif;text-align:center;margin-top:48px}";
  h += "a.btn{display:inline-block;padding:20px 44px;font-size:26px;color:#fff;";
  h += "background:#1f5e3a;border-radius:12px;text-decoration:none}";
  h += "a.off{background:#9b1c2a}</style></head><body>";
  h += "<h1>ESP32 Switch</h1>";
  if (ledOn) {
    h += "<p>The light is <b>ON</b></p><a class='btn off' href='/off'>Turn OFF</a>";
  } else {
    h += "<p>The light is <b>OFF</b></p><a class='btn' href='/on'>Turn ON</a>";
  }
  h += "</body></html>";
  return h;
}

void handleRoot() {
  server.send(200, "text/html", buildPage());
}

void handleOn() {
  ledOn = true;
  digitalWrite(LED_PIN, HIGH);
  server.sendHeader("Location", "/");     // send the browser back to the page
  server.send(303);
}

void handleOff() {
  ledOn = false;
  digitalWrite(LED_PIN, LOW);
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleNotFound() {
  server.send(404, "text/plain", "Page not found");
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Open this on your phone: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.onNotFound(handleNotFound);
  server.begin();
}

void loop() {
  server.handleClient();
}
