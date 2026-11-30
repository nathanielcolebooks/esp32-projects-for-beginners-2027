const int BUZZER_PIN = 25;

// Note frequencies in hertz
const int C4 = 262, D4 = 294, E4 = 330, F4 = 349, G4 = 392, A4 = 440;

int melody[] = { C4, C4, G4, G4, A4, A4, G4,  F4, F4, E4, E4, D4, D4, C4 };
int beats[]  = {  1,  1,  1,  1,  1,  1,  2,   1,  1,  1,  1,  1,  1,  2 };
const int BEAT_MS = 400;

void setup() {
  ledcAttach(BUZZER_PIN, 2000, 8);
}

void loop() {
  int count = sizeof(melody) / sizeof(melody[0]);
  for (int i = 0; i < count; i++) {
    ledcWriteTone(BUZZER_PIN, melody[i]);      // start the note
    delay(beats[i] * BEAT_MS - 50);
    ledcWriteTone(BUZZER_PIN, 0);              // a short gap between notes
    delay(50);
  }
  delay(3000);
}
