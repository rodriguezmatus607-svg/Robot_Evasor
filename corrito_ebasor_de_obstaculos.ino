#include <Servo.h>

// ==================================
// CONFIGURACION DE PINES
// ==================================

#define TRIG 3
#define ECHO 4

#define SERVO_PIN 2

// Puente H L298N
#define ENA 6
#define IN1 7
#define IN2 8
#define IN3 9
#define IN4 10
#define ENB 11

// LEDS Y BUZZER
#define LED_BLANCO A4
#define LED_VERDE A0
#define LED_AMARILLO A1
#define LED_ROJO A2
#define BUZZER A3

Servo sensorServo;

// ==================================
// VARIABLES
// ==================================

int velocidadMaxima = 160;

int distanciaIzquierda;
int distanciaDerecha;

// ==================================
// CONTROL DE MOTORES
// ==================================

void motores(int izquierdo, int derecho) {

  // MOTOR IZQUIERDO
  if (izquierdo >= 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  }

  // MOTOR DERECHO
  if (derecho >= 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }

  analogWrite(ENA, constrain(abs(izquierdo), 0, 255));
  analogWrite(ENB, constrain(abs(derecho), 0, 255));
}

// ==================================
// DETENER
// ==================================

void detener() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// ==================================
// MEDIR DISTANCIA
// ==================================

int medirDistancia() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  long duracion = pulseIn(ECHO, HIGH, 25000);

  if (duracion == 0) {
    return 300;
  }

  return duracion * 0.0343 / 2;
}

// ==================================
// ACTUALIZAR LEDS
// ==================================

void actualizarLuces(int distancia) {

  // BLANCOS Y VERDES SIEMPRE ENCENDIDOS
  digitalWrite(LED_BLANCO, HIGH);
  digitalWrite(LED_VERDE, HIGH);

  // AMARILLOS: MENOS DE 90 CM
  if (distancia < 90) {
    digitalWrite(LED_AMARILLO, HIGH);
  } else {
    digitalWrite(LED_AMARILLO, LOW);
  }

  // ROJOS: MENOS DE 50 CM
  if (distancia < 50) {
    digitalWrite(LED_ROJO, HIGH);
  } else {
    digitalWrite(LED_ROJO, LOW);
  }
}

// ==================================
// MOVIMIENTOS
// ==================================

void avanzar(int velocidad) {
  motores(velocidad, velocidad);
}

void retroceder(int velocidad) {
  motores(-velocidad, -velocidad);
}

// GIROS CORREGIDOS
// CONSERVAR ESTA CONFIGURACION

void girarIzquierda() {
  motores(velocidadMaxima, -velocidadMaxima);
}

void girarDerecha() {
  motores(-velocidadMaxima, velocidadMaxima);
}

// ==================================
// EXPLORAR AMBOS LADOS
// ==================================

void explorar() {

  // MEDIR IZQUIERDA
  sensorServo.write(0);
  delay(800);

  distanciaIzquierda = medirDistancia();

  delay(200);

  // MEDIR DERECHA
  sensorServo.write(180);
  delay(800);

  distanciaDerecha = medirDistancia();

  delay(200);

  // REGRESAR AL CENTRO
  sensorServo.write(90);
  delay(500);
}

// ==================================
// EVITAR OBSTACULO
// ==================================

void evitarObstaculo() {

  // DETENER CARRO
  detener();

  // BUZZER DURANTE 1 SEGUNDO
  digitalWrite(BUZZER, HIGH);
  delay(1000);
  digitalWrite(BUZZER, LOW);

  // EXPLORAR LOS DOS LADOS
  explorar();

  // RETROCEDER ANTES DE GIRAR
  retroceder(velocidadMaxima * 70 / 100);
  delay(500);

  detener();
  delay(200);

  // ELEGIR EL LADO CON MAYOR ESPACIO

  if (distanciaIzquierda > distanciaDerecha) {

    // GIRAR A LA IZQUIERDA
    girarIzquierda();
    delay(650);

  } else {

    // GIRAR A LA DERECHA
    girarDerecha();
    delay(650);

  }

  // DETENER DESPUES DEL GIRO
  detener();
  delay(200);

  // CENTRAR SENSOR
  sensorServo.write(90);
  delay(300);
}

// ==================================
// CONFIGURACION INICIAL
// ==================================

void setup() {

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(LED_BLANCO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARILLO, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // LEDS INICIALES
  digitalWrite(LED_BLANCO, HIGH);
  digitalWrite(LED_VERDE, HIGH);
  digitalWrite(LED_AMARILLO, LOW);
  digitalWrite(LED_ROJO, LOW);
  digitalWrite(BUZZER, LOW);

  sensorServo.attach(SERVO_PIN);
  sensorServo.write(90);

  detener();

  delay(1000);
}

// ==================================
// CICLO PRINCIPAL
// ==================================

void loop() {

  // SENSOR AL CENTRO
  sensorServo.write(90);

  // MEDIR DISTANCIA
  int distancia = medirDistancia();

  // ACTUALIZAR LEDS
  actualizarLuces(distancia);

  // MENOS DE 20 CM
  if (distancia < 20) {

    evitarObstaculo();

  }

  // DE 20 A MENOS DE 50 CM
  else if (distancia < 50) {

    avanzar(velocidadMaxima * 65 / 100);

  }

  // DE 50 A MENOS DE 90 CM
  else if (distancia < 90) {

    avanzar(velocidadMaxima * 80 / 100);

  }

  // 90 CM O MAS
  else {

    avanzar(velocidadMaxima);

  }

  delay(50);
}