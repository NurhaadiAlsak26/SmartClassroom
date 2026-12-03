# Smart Classroom – ESP32

**Nama:** Muhammad Nurhaadi Alsak  
**NIM:** 2622026

## Fungsi
Mengaktifkan kipas DC melalui relay jika suhu dari DHT22 lebih dari 30°C dan PIR mendeteksi gerakan. Jika salah satu syarat tidak terpenuhi, kipas dimatikan. OLED menampilkan suhu, deteksi gerakan, dan status kipas.

## Pin
- DHT22 DATA: GPIO 4
- PIR OUT: GPIO 5
- OLED SDA: GPIO 21
- OLED SCL: GPIO 22
- Relay IN: GPIO 18

## Library Arduino IDE
Pasang melalui Library Manager:
- DHT sensor library by Adafruit
- Adafruit Unified Sensor
- Adafruit GFX Library
- Adafruit SSD1306

## Catatan konfigurasi
- Kode mengasumsikan relay aktif LOW. Jika modul relay aktif HIGH, ubah `RELAY_ACTIVE_LOW` menjadi `false`.
- Alamat OLED yang digunakan adalah `0x3C`. Sesuaikan jika modul Anda menggunakan alamat berbeda.
- PIR mendeteksi gerakan, bukan memastikan keberadaan orang yang diam.
- Pastikan sinyal OUT PIR ke ESP32 tidak lebih dari 3,3 V.
- Kipas 12 V memakai catu daya eksternal melalui COM dan NO relay. Jangan memberi daya kipas langsung dari pin ESP32.
- Pastikan rating kontak relay sesuai dengan arus kipas dan gunakan rangkaian yang aman.

## Upload
Buka file `.ino` dengan Arduino IDE, pilih board ESP32 yang sesuai dan port yang benar, lalu Verify dan Upload.
