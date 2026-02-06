#include <DHT.h>

// --- KONFIGURASI PIN ---
#define PIN_MQ2 34      // Pin Analog untuk MQ-2
#define PIN_DHT 4       // Pin Data untuk DHT11
#define PIN_BUZZER 5    // Pin Positif untuk Buzzer

// Tipe Sensor DHT
#define DHTTYPE DHT11   
DHT dht(PIN_DHT, DHTTYPE);

// --- KONFIGURASI AMBANG BATAS (THRESHOLD) ---
// Nilai ADC ESP32 berkisar 0 - 4095.
// Sesuaikan nilai ini setelah melihat Serial Monitor.
int gasThreshold = 2000; 

void setup() {
  // Memulai komunikasi Serial untuk debugging
  Serial.begin(115200);
  
  // Inisialisasi Sensor DHT
  dht.begin();
  
  // Konfigurasi Pin
  pinMode(PIN_MQ2, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  
  // Pastikan buzzer mati di awal
  digitalWrite(PIN_BUZZER, LOW);

  Serial.println("Sistem Pendeteksi Kebocoran Gas Dimulai...");
  delay(2000); // Waktu pemanasan sensor sebentar
}

void loop() {
  // 1. Baca Sensor DHT11
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  // 2. Baca Sensor MQ-2 (Nilai Analog)
  int gasValue = analogRead(PIN_MQ2);

  // Cek jika pembacaan DHT gagal
  if (isnan(h) || isnan(t)) {
    Serial.println("Gagal membaca sensor DHT!");
    return;
  }

  // 3. Tampilkan Data di Serial Monitor
  Serial.print("Suhu: ");
  Serial.print(t);
  Serial.print("°C | Kelembaban: ");
  Serial.print(h);
  Serial.print("% | Gas Value: ");
  Serial.println(gasValue);

  // 4. Logika Alarm Kebocoran Gas
  if (gasValue > gasThreshold) {
    Serial.println("⚠️ BAHAYA: TERDETEKSI GAS! ⚠️");
    bunyikanAlarm();
  } else {
    digitalWrite(PIN_BUZZER, LOW); // Matikan buzzer jika aman
  }

  delay(1000); // Update setiap 1 detik
}

// Fungsi untuk membunyikan buzzer (Beep-Beep)
void bunyikanAlarm() {
  digitalWrite(PIN_BUZZER, HIGH);
  delay(100);
  digitalWrite(PIN_BUZZER, LOW);
  delay(100);
}