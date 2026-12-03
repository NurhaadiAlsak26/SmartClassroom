/*
  SMART CLASSROOM
  Kipas otomatis berdasarkan suhu dan deteksi gerakan

  Identitas:
  Nama : Muhammad Nurhaadi Alsak
  NIM  : 2622026

  Logika:
  - Jika suhu > 30 derajat C DAN PIR mendeteksi gerakan:
      Relay ON, kipas ON
  - Selain kondisi tersebut:
      Relay OFF, kipas OFF

  Library Arduino IDE yang diperlukan:
  1. DHT sensor library by Adafruit
  2. Adafruit Unified Sensor
  3. Adafruit GFX Library
  4. Adafruit SSD1306
*/

#include <Wire.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// -------------------- Konfigurasi pin --------------------
#define DHT_PIN       4
#define DHT_TYPE      DHT22
#define PIR_PIN       5
#define RELAY_PIN     18
#define OLED_SDA      21
#define OLED_SCL      22

// -------------------- Pengaturan sistem ------------------
const float BATAS_SUHU = 30.0;

// Banyak modul relay 1-channel aktif LOW.
// Jika relay Anda aktif HIGH, ubah RELAY_ACTIVE_LOW menjadi false.
const bool RELAY_ACTIVE_LOW = true;

// OLED 0.96 inch umumnya memakai resolusi 128 x 64 dan alamat 0x3C.
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDRESS  0x3C

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

bool oledReady = false;
bool fanIsOn = false;

void setFan(bool turnOn) {
  fanIsOn = turnOn;

  // Sesuaikan level sinyal dengan tipe relay.
  if (RELAY_ACTIVE_LOW) {
    digitalWrite(RELAY_PIN, turnOn ? LOW : HIGH);
  } else {
    digitalWrite(RELAY_PIN, turnOn ? HIGH : LOW);
  }
}

void showDisplay(float temperature, bool motionDetected, bool sensorValid) {
  if (!oledReady) return;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("SMART CLASSROOM"));
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  display.setCursor(0, 17);
  if (sensorValid) {
    display.print(F("Suhu: "));
    display.print(temperature, 1);
    display.println(F(" C"));
  } else {
    display.println(F("Suhu: Sensor error"));
  }

  display.setCursor(0, 31);
  display.print(F("Gerakan: "));
  display.println(motionDetected ? F("TERDETEKSI") : F("TIDAK"));

  display.setCursor(0, 46);
  display.print(F("Kipas: "));
  display.println(fanIsOn ? F("ON") : F("OFF"));

  display.display();
}

void setup() {
  Serial.begin(115200);

  // Atur relay dalam keadaan OFF sejak awal untuk menghindari kipas
  // menyala sesaat ketika ESP32 baru dinyalakan.
  digitalWrite(RELAY_PIN, RELAY_ACTIVE_LOW ? HIGH : LOW);
  pinMode(RELAY_PIN, OUTPUT);
  setFan(false);

  pinMode(PIR_PIN, INPUT);

  dht.begin();

  Wire.begin(OLED_SDA, OLED_SCL);
  oledReady = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);

  if (oledReady) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println(F("SMART CLASSROOM"));
    display.println(F("Memulai sistem..."));
    display.display();
  } else {
    Serial.println(F("OLED tidak terdeteksi. Periksa kabel/alamat I2C."));
  }

  Serial.println(F("Smart Classroom siap."));
}

void loop() {
  // Baca sensor
  float temperature = dht.readTemperature();
  bool motionDetected = (digitalRead(PIR_PIN) == HIGH);

  // Jika pembacaan DHT22 gagal, sistem dibuat aman: kipas OFF.
  bool sensorValid = !isnan(temperature);

  bool shouldTurnFanOn = sensorValid &&
                         (temperature > BATAS_SUHU) &&
                         motionDetected;

  setFan(shouldTurnFanOn);

  // Tampilkan informasi pada Serial Monitor
  Serial.println(F("------------------------------"));
  if (sensorValid) {
    Serial.print(F("Suhu       : "));
    Serial.print(temperature, 1);
    Serial.println(F(" C"));
  } else {
    Serial.println(F("Suhu       : GAGAL DIBACA"));
  }

  Serial.print(F("Gerakan    : "));
  Serial.println(motionDetected ? F("TERDETEKSI") : F("TIDAK TERDETEKSI"));

  Serial.print(F("Status kipas: "));
  Serial.println(fanIsOn ? F("ON") : F("OFF"));

  // Perbarui OLED
  showDisplay(temperature, motionDetected, sensorValid);

  delay(2000); // DHT22 sebaiknya tidak dibaca terlalu cepat.
}
