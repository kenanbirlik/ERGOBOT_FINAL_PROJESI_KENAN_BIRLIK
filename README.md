# Ergobot: Otonom Ergonomi ve Odaklanma Asistanı 🚀

Ergobot, masa başı çalışanların duruş bozukluklarını (kamburluk, ekrana fazla yaklaşma) engellemek ve Pomodoro tekniği ile çalışma verimliliğini artırmak için tasarlanmış ESP8266 tabanlı fiziksel bir asistandır.

## 📌 Özellikler
* **Asenkron Zaman Yönetimi:** `millis()` fonksiyonu ile işlemciyi dondurmayan (non-blocking) zaman sayacı.
* **Akıllı Ergonomi Filtresi:** Yalnızca çok yakın mesafe **VE** yetersiz ışık durumunda tetiklenen (false-positive korumalı) uyarı sistemi.
* **Görsel ve Fiziksel Geri Bildirim:** Hata anında mekanik bayrak kaldıran servo motor ve 16x2 I2C LCD ekran ile durumsal emojiler.
* **Yerel Hata Ayıklama (Local Dashboard):** Verilerin anlık olarak Seri Monitör üzerinden loglanması.

## 🛠️ Kullanılan Teknolojiler
* **Mikrodenetleyici:** ESP8266 (NodeMCU V3)
* **Sensörler:** HC-SR04 (Ultrasonik), LDR (Işık)
* **Aktüatörler:** SG90 Servo Motor, Aktif Buzzer
* **Dil:** C++ (Arduino Framework)

## 📂 Klasör Yapısı
* `/src`: Bölünmüş ve modüler hale getirilmiş kaynak kodlar (`Ergobot_V2.ino`, `Config.h`)
* `/docs`: Akademik proje final raporu (PDF)
* `/schematics`: Güç dağıtımı ve pin mimarisi şemaları
* `/media`: Prototip fotoğrafları ve çalışma anı görselleri

## 🚀 Kurulum
1. Repoyu klonlayın: `git clone https://github.com/KULLANICI_ADIN/Ergobot-Otonom-Asistan.git`
2. `src/Ergobot_V2.ino` dosyasını Arduino IDE ile açın.
3. Karta yüklemeden önce `LiquidCrystal_I2C` ve `Servo` kütüphanelerinin kurulu olduğundan emin olun.
