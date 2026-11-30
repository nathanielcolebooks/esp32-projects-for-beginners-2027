// Project 0b: What board do I have?
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.printf("Chip model:    %s\n", ESP.getChipModel());
  Serial.printf("Chip revision: %d\n", ESP.getChipRevision());
  Serial.printf("CPU cores:     %d\n", ESP.getChipCores());
  Serial.printf("CPU speed:     %d MHz\n", ESP.getCpuFreqMHz());
  Serial.printf("Flash size:    %u bytes\n", ESP.getFlashChipSize());
}

void loop() {
}
