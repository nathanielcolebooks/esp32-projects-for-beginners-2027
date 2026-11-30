#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const char* MQTT_HOST = "test.mosquitto.org";
const int   MQTT_PORT = 1883;
const char* TOPIC_BASE = "esp32book/change-this-unique-name";

const int LED_PIN = 4;

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

String topicSet;
String topicState;
unsigned long lastTry = 0;

void publishState(bool on) {
  mqtt.publish(topicState.c_str(), on ? "on" : "off", true);   // true = retained
}

// Called whenever a message arrives on a topic we subscribed to.
void onMessage(char* topic, byte* payload, unsigned int length) {
  String text;
  for (unsigned int i = 0; i < length; i++) text += (char)payload[i];
  text.trim();
  text.toLowerCase();
  Serial.println("Message: " + text);

  if (text == "on") {
    digitalWrite(LED_PIN, HIGH);
    publishState(true);
  } else if (text == "off") {
    digitalWrite(LED_PIN, LOW);
    publishState(false);
  }                                    // anything else is ignored
}

bool connectMqtt() {
  String clientId = "esp32-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  if (!mqtt.connect(clientId.c_str())) {
    Serial.print("MQTT failed, state ");
    Serial.println(mqtt.state());
    return false;
  }
  Serial.println("MQTT connected");
  mqtt.subscribe(topicSet.c_str());
  publishState(digitalRead(LED_PIN) == HIGH);
  return true;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  topicSet   = String(TOPIC_BASE) + "/led/set";
  topicState = String(TOPIC_BASE) + "/led/state";

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(onMessage);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(2000);
    return;
  }
  if (!mqtt.connected()) {
    if (millis() - lastTry > 5000) {
      lastTry = millis();
      connectMqtt();
    }
    return;
  }
  mqtt.loop();
}
