#include <LittleFS.h>

const char* LOG_FILE = "/log.txt";
const int POT_PIN = 34;
unsigned long lastLog = 0;

void printLog() {
  File f = LittleFS.open(LOG_FILE, "r");
  if (!f) {
    Serial.println("No log file yet.");
    return;
  }
  while (f.available()) Serial.write(f.read());
  f.close();
}

void appendLine() {
  File f = LittleFS.open(LOG_FILE, FILE_APPEND);
  if (!f) {
    Serial.println("Could not open the log file.");
    return;
  }
  f.printf("%lu s, %d\n", millis() / 1000, analogRead(POT_PIN));
  f.close();
}

void setup() {
  Serial.begin(115200);
  if (!LittleFS.begin(true)) {                  // true = format if it fails to mount
    Serial.println("LittleFS could not start.");
    while (true) delay(1000);
  }
  Serial.println("Logging every 5 seconds.");
  Serial.println("Type r = read the log, i = free space, c = clear the log.");
}

void loop() {
  if (millis() - lastLog >= 5000) {
    lastLog = millis();
    appendLine();
  }

  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'r') {
      printLog();
    } else if (c == 'c') {
      LittleFS.remove(LOG_FILE);
      Serial.println("Log cleared.");
    } else if (c == 'i') {
      Serial.printf("Used %u of %u bytes\n",
                    (unsigned)LittleFS.usedBytes(), (unsigned)LittleFS.totalBytes());
    }
  }
}
