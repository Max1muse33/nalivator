// Поочередное считывание весов с общим SCK

// Пины DOUT для каждого датчика
#define DOUT1 4
#define DOUT2 5  
#define DOUT3 6
#define DOUT4 7

// Общий SCK
#define SCK_PIN 12

// Переменные для хранения значений
long scaleValues[4] = {0, 0, 0, 0};
int currentScale = 0; // Какой датчик читаем сейчас
unsigned long lastReadTime = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Поочередное чтение 4 весов");
  
  // Настройка пинов
  pinMode(SCK_PIN, OUTPUT);
  pinMode(DOUT1, INPUT);
  pinMode(DOUT2, INPUT);
  pinMode(DOUT3, INPUT);
  pinMode(DOUT4, INPUT);
  
  digitalWrite(SCK_PIN, LOW);
  
  Serial.println("Читаем по очереди: 1->2->3->4");
}

long readSingleScale(int dout_pin) {
  // Выбираем нужный пин
  int pinToRead = dout_pin;
  
  // Ждем готовности ТОЛЬКО выбранного датчика
  unsigned long timeout = millis();
  while(digitalRead(pinToRead) == HIGH) {
    if(millis() - timeout > 100) {
      return 0; // Таймаут
    }
  }
  
  // Читаем 24 бита ТОЛЬКО с этого датчика
  unsigned long data = 0;
  
  for(int i = 0; i < 24; i++) {
    digitalWrite(SCK_PIN, HIGH);
    delayMicroseconds(1);
    digitalWrite(SCK_PIN, LOW);
    delayMicroseconds(1);
    
    data = data << 1;
    if(digitalRead(pinToRead) == HIGH) {
      data |= 1;
    }
  }
  
  // 25-й импульс
  digitalWrite(SCK_PIN, HIGH);
  delayMicroseconds(1);
  digitalWrite(SCK_PIN, LOW);
  
  // Преобразуем в число со знаком
  if(data & 0x800000) {
    return (long)(data | 0xFF000000);
  } else {
    return (long)data;
  }
}

void loop() {
  // Читаем только один датчик за цикл
  if(millis() - lastReadTime > 100) { // Читаем каждые 100мс
    switch(currentScale) {
      case 0:
        scaleValues[0] = readSingleScale(DOUT1);
        break;
      case 1:
        scaleValues[1] = readSingleScale(DOUT2);
        break;
      case 2:
        scaleValues[2] = readSingleScale(DOUT3);
        break;
      case 3:
        scaleValues[3] = readSingleScale(DOUT4);
        break;
    }
    
    // Переходим к следующему датчику
    currentScale = (currentScale + 1) % 4;
    lastReadTime = millis();
    
    // Выводим все значения
    Serial.print("Вес1:");
    Serial.print(scaleValues[0]);
    Serial.print(" Вес2:");
    Serial.print(scaleValues[1]);
    Serial.print(" Вес3:");
    Serial.print(scaleValues[2]);
    Serial.print(" Вес4:");
    Serial.println(scaleValues[3]);
  }
  
  // Небольшая задержка
  delay(10);
}