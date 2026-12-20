#include <Servo.h>

#define M_DIR_A 3
#define M_DIR_B 5
#define M_ESQ_A 6
#define M_ESQ_B 9
#define SENSOR 2
#define LED_OK 12
#define LED_OBS 13
#define PINO_SERVO 11

Servo servo;

const int velD=230;
const int velE=230;
const int ativo=LOW;
const unsigned long tRecuar=700;
const unsigned long tRodar=650;
const unsigned long pausaServo=2000;
const unsigned long tempoServo=10000;
const int angRepouso=90;
const int angAtivo=30;

unsigned long tServo=0;
bool servoOn=false;

void parar() {
  analogWrite(M_DIR_A,0);
  digitalWrite(M_DIR_B,LOW);
  analogWrite(M_ESQ_A,0);
  digitalWrite(M_ESQ_B,LOW);
}

void frente() {
  digitalWrite(M_DIR_A,LOW);
  analogWrite(M_DIR_B,velD);
  analogWrite(M_ESQ_A,velE);
  digitalWrite(M_ESQ_B,LOW);
}

void tras() {
  digitalWrite(M_DIR_A,velD);
  analogWrite(M_DIR_B,LOW);
  analogWrite(M_ESQ_A,LOW);
  digitalWrite(M_ESQ_B,velE);
}

void esquerda() {
  analogWrite(M_DIR_A,velD);
  digitalWrite(M_DIR_B,LOW);
  analogWrite(M_ESQ_A,velE);
  digitalWrite(M_ESQ_B,LOW);
}

void moverServo() {
  unsigned long agora=millis();

  if (!servoOn) {
    if (agora-tServo>=pausaServo) {
      servoOn=true;
      tServo=agora;
      servo.write(angAtivo);
    }
  } else {
    if (agora-tServo>=tempoServo) {
      servoOn=false;
      tServo=agora;
      servo.write(angRepouso);
    }
  }
}

void setup() {
  pinMode(M_DIR_A,OUTPUT);
  pinMode(M_DIR_B,OUTPUT);
  pinMode(M_ESQ_A,OUTPUT);
  pinMode(M_ESQ_B,OUTPUT);
  pinMode(SENSOR,INPUT);
  pinMode(LED_OK,OUTPUT);
  pinMode(LED_OBS,OUTPUT);

  servo.attach(PINO_SERVO);
  servo.write(angRepouso);
  tServo=millis();

  digitalWrite(LED_OK,HIGH);
  digitalWrite(LED_OBS,LOW);
  frente();
}

void loop() {
  moverServo();

  if (digitalRead(SENSOR)==ativo) {
    digitalWrite(LED_OBS,HIGH);
    digitalWrite(LED_OK,LOW);

    parar();
    delay(120);
    moverServo();

    tras();
    delay(tRecuar);
    moverServo();

    parar();
    delay(120);
    moverServo();

    esquerda();
    delay(tRodar);
    moverServo();

    parar();
    delay(120);
    moverServo();
  } else {
    digitalWrite(LED_OK,HIGH);
    digitalWrite(LED_OBS,LOW);
    frente();
  }
}
