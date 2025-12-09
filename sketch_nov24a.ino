#include "HX711.h"
#include <Servo.h>

// Пины
#define PUMP_1 A4
#define PUMP_2 A3
#define PUMP_3 A5
#define SERVO_PIN 3
#define HX711_SCK 12
#define SCALE_DT 4

// Объекты
HX711 scale;
Servo myServo;

// Переменные
int servoAngle = 90;
bool pump1 = false;
bool pump2 = false;
bool pump3 = false;

void setup() {
  Serial.begin(9600);
  Serial.println("=== НАСОСЫ + СЕРВО + ВЕСЫ ===");
  
  // Настройка насосов
  pinMode(PUMP_1, OUTPUT);
  pinMode(PUMP_2, OUTPUT);
  pinMode(PUMP_3, OUTPUT);
  allOff();
  
  // Настройка серво
  myServo.attach(SERVO_PIN);
  myServo.write(servoAngle);
  Serial.print("Серво: ");
  Serial.print(servoAngle);
  Serial.println("°");
  
  // Настройка весов
  scale.begin(SCALE_DT, HX711_SCK);
  scale.set_scale(-470);
  scale.tare();
  Serial.println("ВЕСЫ: 0.0g");
  
  help();
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') return;
    
    // ВЕСЫ - ОТДЕЛЬНО БЫСТРО
    if (c == 'w') {
      showWeight();
      return; // После показа веса выходим
    }
    
    // СПРАВКА
    if (c == '?') {
      help();
      return;
    }
    
    // НАСОСЫ
    if (c == '1') toggle(PUMP_1, &pump1, 1);
    else if (c == '2') toggle(PUMP_2, &pump2, 2);
    else if (c == '3') toggle(PUMP_3, &pump3, 3);
    else if (c == 'a') toggleAll();
    else if (c == 'x') allOff();
    
    // ОБНУЛЕНИЕ ВЕСОВ
    else if (c == 't') {
      scale.tare();
      Serial.println("TARE: 0.0g");
    }
    
    // СЕРВО
    else if (c == 's') {
      delay(10);
      if (Serial.available()) {
        String num = Serial.readStringUntil('\n');
        setServo(num.toInt());
      }
    }
    // ЧИСЛО = УГОЛ СЕРВО
    else if (c >= '0' && c <= '9') {
      String num = "";
      num += c;
      while(Serial.available()) {
        char n = Serial.read();
        if (n >= '0' && n <= '9') num += n;
      }
      setServo(num.toInt());
    }
    
    // ПОКАЗАТЬ СОСТОЯНИЕ
    else if (c == 'i') status();
    
    else Serial.println("?");
  }
}

// Функция переключения насоса
void toggle(int pin, bool* state, int num) {
  *state = !(*state);
  digitalWrite(pin, *state ? HIGH : LOW);
  Serial.print("P");
  Serial.print(num);
  Serial.print(": ");
  Serial.println(*state ? "ON" : "OFF");
  
  // После переключения насоса показываем вес
  showWeight();
}

// Переключить все насосы
void toggleAll() {
  if (!pump1 && !pump2 && !pump3) {
    // Все выключены - включаем
    pump1 = pump2 = pump3 = true;
    digitalWrite(PUMP_1, HIGH);
    digitalWrite(PUMP_2, HIGH);
    digitalWrite(PUMP_3, HIGH);
    Serial.println("ALL: ON");
  } else {
    // Что-то включено - выключаем
    allOff();
  }
  showWeight();
}

// Выключить все
void allOff() {
  pump1 = pump2 = pump3 = false;
  digitalWrite(PUMP_1, LOW);
  digitalWrite(PUMP_2, LOW);
  digitalWrite(PUMP_3, LOW);
  Serial.println("ALL: OFF");
  showWeight();
}

// Установить угол серво
void setServo(int angle) {
  if (angle < 0 || angle > 180) {
    Serial.println("ERR: 0-180");
    return;
  }
  servoAngle = angle;
  myServo.write(angle);
  Serial.print("SERVO: ");
  Serial.print(angle);
  Serial.println("°");
}

// ОТДЕЛЬНЫЙ БЫСТРЫЙ ПОКАЗ ВЕСА
void showWeight() {
  float w = abs(scale.get_units(3));
  Serial.print("SCALE: ");
  Serial.print(w, 1);
  Serial.println("g");
}

// Показать состояние
void status() {
  Serial.println("=== STATUS ===");
  
  // Насосы
  Serial.print("PUMPS: P1:");
  Serial.print(pump1 ? "ON " : "OFF ");
  Serial.print("P2:");
  Serial.print(pump2 ? "ON " : "OFF ");
  Serial.print("P3:");
  Serial.println(pump3 ? "ON" : "OFF");
  
  // Серво
  Serial.print("SERVO: ");
  Serial.print(servoAngle);
  Serial.println("°");
  
  // Весы
  showWeight();
  Serial.println("==============");
}

// Справка
void help() {
  Serial.println("\n=== КОМАНДЫ ===");
  Serial.println("w - ВЕС (отдельно быстро)");
  Serial.println("t - обнулить весы");
  Serial.println("1,2,3 - насос вкл/выкл");
  Serial.println("a - все вкл/выкл");
  Serial.println("x - все выкл");
  Serial.println("s90 - серво на 90°");
  Serial.println("90 - серво на 90°");
  Serial.println("i - состояние всего");
  Serial.println("? - помощь");
  Serial.println();
  Serial.println("ПРИМЕР: w → SCALE: 123.4g");
}