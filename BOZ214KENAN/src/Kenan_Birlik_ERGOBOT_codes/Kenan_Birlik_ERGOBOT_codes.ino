#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// LCD Adresi
LiquidCrystal_I2C lcd(0x27, 16, 2); 
Servo uyariciServo;

// Pin Tanımlamaları
const int trigPin = D5; 
const int echoPin = D6;
const int ldrPin  = D7; 
const int buzzerPin = D8;
const int servoPin  = D3;

// DEMO SÜRELERİ (Güncellendi)
// 2 Dakika Odaklanma = 120.000 milisaniye
// 30 Saniye Mola = 30.000 milisaniye
unsigned long calismaSuresi = 120000; 
unsigned long molaSuresi = 30000;     

// Durum ve Zaman Değişkenleri
unsigned long baslangicZamani = 0;
unsigned long sonOlcumZamani = 0;
long toplamMesafe = 0; 
int olcumSayisi = 0; 
long ortalamaMesafe = 0;
bool masadaMi = false; 
bool molaZamani = false;

// Emojiler (Özel Karakterler)
byte mutlu[8] = {0b00000, 0b01010, 0b01010, 0b00000, 0b10001, 0b01110, 0b00000, 0b00000};
byte uzgun[8] = {0b00000, 0b01010, 0b01010, 0b00000, 0b01110, 0b10001, 0b00000, 0b00000};
byte kupa[8]  = {0b11111, 0b10101, 0b11111, 0b01110, 0b00100, 0b00100, 0b01110, 0b00000};

void setup() {
  Serial.begin(115200);
  
  pinMode(trigPin, OUTPUT); 
  pinMode(echoPin, INPUT);
  pinMode(ldrPin, INPUT); 
  pinMode(buzzerPin, OUTPUT);
  
  uyariciServo.attach(servoPin); 
  uyariciServo.write(0); 
  
  // LCD Ekran Kurulumu (Yarın yeni ekran takıldığında anında çalışacak)
  lcd.init(); 
  lcd.backlight();
  lcd.createChar(0, mutlu); 
  lcd.createChar(1, uzgun); 
  lcd.createChar(2, kupa);

  Serial.println("\n--- ERGOBOT LOCAL V2.0 BASLADI ---");
  lcd.setCursor(0, 0); lcd.print("ERGOBOT V2.0");
  lcd.setCursor(0, 1); lcd.print("Sistem Hazir...");
  delay(3000);
  lcd.clear();
}

void loop() {
  long anlikMesafe = mesafeOlc();
  int isik = digitalRead(ldrPin); // HIGH = Karanlık, LOW = Aydınlık

  // Kullanıcı masada mı?
  if (anlikMesafe > 0 && anlikMesafe < 100) {
    if (!masadaMi) {
      masadaMi = true; 
      molaZamani = false; 
      baslangicZamani = millis();
      sonOlcumZamani = millis();
      toplamMesafe = 0; olcumSayisi = 0;
      
      Serial.println("[SİSTEM] Oturum Basladi. (2 Dakikalik Odaklanma)");
      lcd.clear(); lcd.print("Oturum Basladi "); lcd.write(0);
      delay(2000); lcd.clear();
    }
  } else {
    masadaMi = false; 
    lcd.setCursor(0,0); lcd.print("Kullanici Yok   ");
    lcd.setCursor(0,1); lcd.print("Bekleniyor...   ");
    return;
  }

  unsigned long gecenSure = millis() - baslangicZamani;

  if (!molaZamani) {
    // --- ODAKLANMA MODU (2 DAKİKA) ---
    int kalanSaniye = (calismaSuresi - gecenSure) / 1000;

    // Her saniye Seri Monitör yedeklemesi
    if (millis() - sonOlcumZamani >= 1000) {
      sonOlcumZamani = millis();
      toplamMesafe += anlikMesafe; olcumSayisi++;
      
      Serial.print("[ODAK] Kalan Sure: "); Serial.print(kalanSaniye);
      Serial.print(" sn | Mesafe: "); Serial.print(anlikMesafe);
      Serial.print(" cm | Isik: "); Serial.println(isik == HIGH ? "KARANLIK" : "AYDINLIK");
    }

    // İhlal Kontrolleri ve Ekran/Fiziksel Çıktılar
    if (anlikMesafe < 40 && isik == HIGH) {
      Serial.println("[UYARI] CIFT IHLAL! (Yakin + Karanlik)");
      lcd.clear();
      lcd.setCursor(0, 0); lcd.print("--- TEHLIKE! ---");
      lcd.setCursor(0, 1); lcd.print("Postur & Isik! "); lcd.write(1);
      tone(buzzerPin, 1000, 200); 
      uyariciServo.write(25); delay(300); uyariciServo.write(0); delay(700);
      lcd.clear();
    }
    else if (anlikMesafe < 40 && isik == LOW) {
      lcd.setCursor(0, 0); lcd.print("Hey! Uzaklas... "); lcd.write(1);
      lcd.setCursor(0, 1); lcd.print("Mesafe Cok Yakin");
    }
    else if (anlikMesafe >= 40 && anlikMesafe < 80 && isik == HIGH) {
      lcd.setCursor(0, 0); lcd.print("Isigi Ac Lutfen!");
      lcd.setCursor(0, 1); lcd.print("Gozlerin Yorulur");
    }
    else if (anlikMesafe >= 80) {
      lcd.setCursor(0, 0); lcd.print("Uzaktan Bakma!  ");
      lcd.setCursor(0, 1); lcd.print("Gozunu Bozabilir");
    }
    else {
      lcd.setCursor(0, 0); lcd.print("Odak: "); zamanYazdir(kalanSaniye); lcd.print("   "); lcd.write(0);
      lcd.setCursor(0, 1); lcd.print("Durum: Harika!  ");
    }

    // 2 Dakika bittiyse tebrik et ve 30 saniyelik molaya geç
    if (gecenSure >= calismaSuresi) {
      molaZamani = true; baslangicZamani = millis();
      if (olcumSayisi > 0) ortalamaMesafe = toplamMesafe / olcumSayisi;

      Serial.println("\n[SİSTEM] Tebrikler! Odaklanma bitti, Mola basliyor.");
      lcd.clear();
      lcd.setCursor(0, 0); lcd.print("TEBRIKLER!  "); lcd.write(2); 
      lcd.setCursor(0, 1); lcd.print("Arayi Hak Ettin!");
      
      for (int i = 0; i < 3; i++) { tone(buzzerPin, 1300, 150); delay(250); }
      delay(2000); lcd.clear();
    }

  } else {
    // --- MOLA MODU (30 SANİYE) ---
    int kalanMola = (molaSuresi - gecenSure) / 1000;

    lcd.setCursor(0, 0); lcd.print("Mola! Ort: "); lcd.print(ortalamaMesafe); lcd.print("cm");
    lcd.setCursor(0, 1); lcd.print("Kalan: "); zamanYazdir(kalanMola); lcd.print("    ");

    if (gecenSure >= molaSuresi) {
      molaZamani = false; baslangicZamani = millis(); toplamMesafe = 0; olcumSayisi = 0;
      Serial.println("\n[SİSTEM] Mola bitti. Yeni oturum basliyor.\n");
      lcd.clear(); lcd.print("Tekrar Basliyor!");
      tone(buzzerPin, 800, 400); delay(1000); lcd.clear();
    }
  }
}

long mesafeOlc() {
  digitalWrite(trigPin, LOW); delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); delayMicroseconds(10); digitalWrite(trigPin, LOW);
  long sure = pulseIn(echoPin, HIGH, 30000);
  if (sure == 0) return 999;
  return sure * 0.034 / 2;
}

void zamanYazdir(int toplamSaniye) {
  int dakika = toplamSaniye / 60; int saniye = toplamSaniye % 60;
  if (dakika < 10) lcd.print("0"); lcd.print(dakika); lcd.print(":");
  if (saniye < 10) lcd.print("0"); lcd.print(saniye);
}