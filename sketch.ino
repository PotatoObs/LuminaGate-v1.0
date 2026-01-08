//library
/*
DON'T FORGET TO INSTALL THE LIBRARIES FIRST!
*/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

//alamat I2C dengan ukurannya (biasanya 0x27, dengan ukuran 16 x 2 baris)
LiquidCrystal_I2C lcd(0x27, 16, 2);
//objek Servo bernama servo
Servo servo;

//pin LDR
int pinLDR = A7;

void setup() {
  // put your setup code here, to run once:
  servo.attach(9); //menginisialisasi pin servo

  //inisialisasi LCD
  lcd.init();
  lcd.backlight(); //menyalakan lampu latar lcd

  lcd.setCursor(0, 0); // menempatkan kursor (posisi tulis) pada layar LCD di kolom pertama (0) dan baris pertama (0)
  lcd.print("PINTU OTOMATIS");
  delay(1000); //delay 2 detik
  lcd.clear();
}

void loop() {
  // put your main code here, to run repeatedly:
  int nilaiCahaya = analogRead(pinLDR); //membaca nilai analog dari pinLDR

  lcd.setCursor(0, 0); //menempatkan kursor (posisi tulis) pada layar LCD di kolom pertama (0) dan baris pertama (0)
  //tampilkan nilai cahaya
  lcd.print("Cahaya: ");
  lcd.print(nilaiCahaya);
  lcd.print("   "); // Spasi untuk menghapus sisa angka sebelumnya

  lcd.setCursor(0, 1); //pindah ke baris kedua
  //jika nilai Lux < 500 = gelap
  if (nilaiCahaya < 500) {
    servo.write(0); //menutup servo (gerakan 0 derajat)
    delay(15); //jeda 15 ms agar gerakan servo lebih halus
    lcd.print("Status: TERTUTUP"); //tampilan pesan lcd
  } else {
    servo.write(90); //membuka servo 90 derajat
    delay(15); //jeda 15 ms agar gerakan servo lebih halus
    lcd.print("Status: TERBUKA "); //tampilan pesan lcd
  }
}
