#define PIR_PIN 13
#define BUZZER_PIN 12
#define LED_PIN 14   // LED fisik

#define BLYNK_TEMPLATE_ID "TMPL6vUxAlCZw"
#define BLYNK_TEMPLATE_NAME "Alat Pendeteksi Gerakan Hewan liar"
#define BLYNK_AUTH_TOKEN "d8CzugtEBv0FlQm1f4RXo6vusgxTlDzh"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Sauqi";
char pass[] = "upinipin";

void setup() {
  Serial.begin(9600);

  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);   // setup LED fisik

  digitalWrite(LED_PIN, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();

  int motion = digitalRead(PIR_PIN);

  // Jika ada gerakan
  if (motion == HIGH) {
    Serial.println("Gerakan terdeteksi!");

    tone(BUZZER_PIN, 1000);
    digitalWrite(LED_PIN, HIGH);  // LED fisik nyala

    // Kirim ke Blynk
    Blynk.virtualWrite(V1, "Hewan Terdeteksi!");
    Blynk.virtualWrite(V2, 255); // LED merah ON di Blynk
    Blynk.virtualWrite(V3, 0);   // LED hijau OFF di Blynk
  } 
  else {
    Serial.println("gaada hewan awokawok");

    noTone(BUZZER_PIN);
    digitalWrite(LED_PIN, LOW);   // LED fisik mati

    // Kirim ke Blynk
    Blynk.virtualWrite(V1, "Tidak Ada Hewan");
    Blynk.virtualWrite(V2, 0);   // LED merah OFF di Blynk
    Blynk.virtualWrite(V3, 255); // LED hijau ON di Blynk
  }

  delay(200);
}
