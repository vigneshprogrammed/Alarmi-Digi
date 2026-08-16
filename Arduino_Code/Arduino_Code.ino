//Code by Vignesh from Vignesh Softwares

#define SPEAKER_PIN 11
#include <Arduino.h>
String data = "";

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(SPEAKER_PIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  beepCheck();
}

void loop() {
  // put your main code here, to run repeatedly:
  if (Serial.available()) {
    data = Serial.readStringUntil("\n");  
    if (data.indexOf(":")) {
      int p = data.indexOf(":");
      if (p >= 0) {
        int hr = data.substring(0, p).toInt();
        bool isPM = (data.indexOf("PM") >= 0 || data.indexOf("pm") >= 0);
        int ms = data.substring(p + 1, p + 3).toInt();
        
        beepCall(hr, ms, isPM);
      }
    }
  }
  delay(1000);
}

void beepCheck() {
  digitalWrite(LED_BUILTIN, HIGH);
  for (int i = 0; i < 3; i++) {
    analogWrite(SPEAKER_PIN, 200);
    delay(500);
    analogWrite(SPEAKER_PIN, 0);
    delay(500);
  }
  digitalWrite(LED_BUILTIN, LOW);
}

void beepCall(int hr, int ms, bool isPM) {
  for (int i = 1; i <= hr; i++) {
    ringBell();
    delay(500);
  }
  
  if (isPM) {
    tone(SPEAKER_PIN, 500);
  } else {
    tone(SPEAKER_PIN, 1500);
  }
  delay(500);
  noTone(SPEAKER_PIN);
}

void ringBell() {
  tone(SPEAKER_PIN, 660);
  delay(700);
  tone(SPEAKER_PIN, 550);
  delay(700);
  tone(SPEAKER_PIN, 440);
  delay(700);
  noTone(SPEAKER_PIN);
  delay(200);
}