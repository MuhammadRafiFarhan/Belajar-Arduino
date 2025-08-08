// Library yang digunakan
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <NewPing.h>

// Konfigurasi Pin & Konstanta
#define TRIGGER_PIN 3        // Pin Trigger Sensor ke Pin Digital 3 Arduino
#define ECHO_PIN 4           // Pin Echo Sensor ke Pin Digital 4 Arduino
#define MAX_DISTANCE 200     // Jarak Maksimum Sensor (200 cm)

// Inisialisasi objek sensor ultrasonik
NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

// Inisialisasi LCD I2C (alamat 0x27, ukuran 16x2)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Variabel
int jarak = 0;
int distance;
const int Buzzer = 8;  // Pin Buzzer di Digital 8 Arduino
const int ledR = 5;    // LED Merah di Digital 5 Arduino
const int ledY = 6;    // LED Kuning di Digital 6 Arduino
const int ledG = 7;    // LED Hijau di Digital 7 Arduino

int BuzzerState = LOW;
unsigned long previousMillis = 0;
const long interval = 100;   // Delay buzzer jarak dekat
const long interval2 = 500;  // Delay buzzer jarak sedang

// ===================================================================
// Setup
// ===================================================================
void setup() {
  lcd.begin();
  lcd.backlight();

  pinMode(ledR, OUTPUT);
  pinMode(ledY, OUTPUT);
  pinMode(ledG, OUTPUT);
  pinMode(Buzzer, OUTPUT);
}

// ===================================================================
// Loop Utama
// ===================================================================
void loop() {
  distance = sonar.ping_cm();  // Baca jarak dari sensor
  jarak = distance;

  if (jarak <= 0) {
    jarak = 0;
    digitalWrite(Buzzer, LOW);
    digitalWrite(ledR, LOW);
    digitalWrite(ledY, LOW);
    digitalWrite(ledG, LOW);
    lcd.setCursor(8, 1);
    lcd.print("Aman    ");
  }
  else if (jarak >= 5 && jarak <= 10) {
    digitalWrite(ledR, HIGH);
    digitalWrite(ledY, LOW);
    digitalWrite(ledG, LOW);
    lcd.setCursor(8, 1);
    lcd.print("BAHAYA! ");
    buzzerDekat();
  }
  else if (jarak >= 11 && jarak <= 20) {
    digitalWrite(ledR, LOW);
    digitalWrite(ledY, HIGH);
    digitalWrite(ledG, LOW);
    lcd.setCursor(8, 1);
    lcd.print("HatiHati");
    buzzerSedang();
  }
  else if (jarak > 20) {
    digitalWrite(ledR, LOW);
    digitalWrite(ledY, LOW);
    digitalWrite(ledG, HIGH);
    lcd.setCursor(8, 1);
    lcd.print("Aman    ");
    digitalWrite(Buzzer, LOW);
  }

  delay(300);  // Update pengukuran setiap 300 ms

  // Tampilkan jarak di LCD
  lcd.setCursor(0, 0);
  lcd.print("Jarak : ");
  lcd.print(sonar.ping_cm());
  lcd.print(" cm ");

  // Tampilkan status
  lcd.setCursor(0, 1);
  lcd.print("Status: ");
}

// ===================================================================
// Fungsi Buzzer Dekat
// ===================================================================
void buzzerDekat() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    BuzzerState = (BuzzerState == LOW) ? HIGH : LOW;
    digitalWrite(Buzzer, BuzzerState);
  }
}

// ===================================================================
// Fungsi Buzzer Sedang
// ===================================================================
void buzzerSedang() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval2) {
    previousMillis = currentMillis;
    BuzzerState = (BuzzerState == LOW) ? HIGH : LOW;
    digitalWrite(Buzzer, BuzzerState);
  }
}
