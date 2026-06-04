#ifndef CONFIG_H
#define CONFIG_H

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// --- NESNELER ---
extern LiquidCrystal_I2C lcd; 
extern Servo uyariciServo;

// --- PIN TANIMLAMALARI ---
const int trigPin = D5; 
const int echoPin = D6;
const int ldrPin  = D7; 
const int buzzerPin = D8;
const int servoPin  = D3;

// --- SÜRELER ---
const unsigned long calismaSuresi = 120000; // 2 Dakika
const unsigned long molaSuresi = 30000;     // 30 Saniye

// --- EMOJİLER (CUSTOM CHARACTERS) ---
extern byte mutlu[8];
extern byte uzgun[8];
extern byte kupa[8];

#endif