
#include <Servo.h>

// ==========================================
// 1. ПОДКЛЮЧЕНИЕ КОМПОНЕНТОВ
// ==========================================

const int ldrPin = A0;       // Датчик освещенности LDR
const int echoPin = 13;      // Ультразвуковой датчик Echo
const int trigPin = 12;      // Ультразвуковой датчик Trig
const int pirPin = 2;        // Датчик движения PIR
const int servoPin = 9;      // Сервопривод двери
const int ledPin = 8;        // Синий светодиод

// ==========================================
// 2. ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ
// ==========================================

Servo myServo;

unsigned long n = 0;         // Номер измерения
int statusNow = 0;           // 0 - нормальное состояние
                             // 1 - обнаружен объект

const float DISTANCE_THRESHOLD = 50.0;

// ==========================================
// 3. НАСТРОЙКА СИСТЕМЫ
// ==========================================

void setup() {

  // Инициализация последовательного порта
  Serial.begin(9600);

  // Настройка контактов
  pinMode(ldrPin, INPUT);
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Начальное состояние ультразвукового датчика
  digitalWrite(trigPin, LOW);

  // Подключение сервопривода
  myServo.attach(servoPin);

  // Начальное положение двери - закрыта
  myServo.write(0);

  // Выключение светодиода
  digitalWrite(ledPin, LOW);

  Serial.println("SYSTEM READY");
}

// ==========================================
// 4. ОСНОВНОЙ ЦИКЛ РАБОТЫ
// ==========================================

void loop() {

  // ----------------------------------------
  // 4.1. ИЗМЕРЕНИЕ РАССТОЯНИЯ (s2)
  // ----------------------------------------

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  // Ожидание Echo с ограничением времени 30 мс
  unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);

  // Перевод времени в расстояние (см)
  float s2 = duration * 0.0343 / 2.0;

  // ----------------------------------------
  // 4.2. СЧИТЫВАНИЕ ДАТЧИКА ДВИЖЕНИЯ (s3)
  // ----------------------------------------

  int s3 = digitalRead(pirPin);

  // ----------------------------------------
  // 4.3. СЧИТЫВАНИЕ ОСВЕЩЕННОСТИ (s1)
  // ----------------------------------------

  int rawLdr = analogRead(ldrPin);

  // Перевод показаний в условные проценты
  int s1 = map(rawLdr, 0, 1023, 100, 0);

  // ----------------------------------------
  // 4.4. УВЕЛИЧЕНИЕ НОМЕРА ИЗМЕРЕНИЯ
  // ----------------------------------------

  n++;

  // ----------------------------------------
  // 4.5. ПЕРЕДАЧА ДАННЫХ ЧЕРЕЗ SERIAL
  // ----------------------------------------

  Serial.print("DATA n=");
  Serial.print(n);

  Serial.print(" s1=");
  Serial.print(s1);

  Serial.print(" s2=");
  Serial.print(s2, 1);

  Serial.print(" s3=");
  Serial.println(s3);

  // ----------------------------------------
  // 4.6. ПРОВЕРКА ПОРОГА РАССТОЯНИЯ
  // ----------------------------------------

  // Если объект находится ближе 50 см
  // и ультразвуковой датчик получил корректный сигнал

  if (s2 > 0 && s2 < DISTANCE_THRESHOLD) {

    // Открываем дверь
    myServo.write(90);

    // Включаем синий светодиод
    digitalWrite(ledPin, HIGH);

    // Фиксируем событие только при изменении состояния
    if (statusNow == 0) {

      Serial.print("EVENT n=");
      Serial.print(n);
      Serial.println(" type=THRESHOLD");

      statusNow = 1;
    }

  } else {

    // Закрываем дверь
    myServo.write(0);

    // Выключаем светодиод
    digitalWrite(ledPin, LOW);

    // Фиксируем возвращение в нормальное состояние
    if (statusNow == 1) {

      Serial.print("EVENT n=");
      Serial.print(n);
      Serial.println(" type=NORMAL");

      statusNow = 0;
    }
  }

  // ----------------------------------------
  // 4.7. ПЕРИОД ИЗМЕРЕНИЙ
  // ----------------------------------------

  delay(2000);
}
