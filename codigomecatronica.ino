#include <Servo.h>
#define DIR_MOTOR_A 3
#define DIR_MOTOR_B 5
#define ESQ_MOTOR_A 6
#define ESQ_MOTOR_B 9
#define SENSOR_PIN 2
#define LED_VERDE 12
#define LED_VERMELHO 13
#define SERVO_PIN 11
Servo meuServo;

const int VEL_DIR = 230;
const int VEL_ESQ = 230;
const int DETECAO_ATIVA = LOW; 
const unsigned long TEMPO_RECUAR_MS = 700;
const unsigned long TEMPO_RODAR_ESQ_MS = 650;
const unsigned long INTERVALO_SERVO_MS = 2000; // A cada 15 s
const unsigned long DURACAO_SERVO_MS = 10000;    // Ativo durante 3 s
const int ANGULO_SERVO_REPOUSO = 90;
const int ANGULO_SERVO_ATIVO = 30;

unsigned long instanteInicioServo = 0;
bool servoEstaAtivo = false;


void parar() {
  analogWrite(DIR_MOTOR_A, 0);
  digitalWrite(DIR_MOTOR_B, LOW);
  analogWrite(ESQ_MOTOR_A, 0);
  digitalWrite(ESQ_MOTOR_B, LOW);
}

void frente() {
 digitalWrite(DIR_MOTOR_A, LOW);
  analogWrite(DIR_MOTOR_B, VEL_DIR);

  analogWrite(ESQ_MOTOR_A, VEL_ESQ);
  digitalWrite(ESQ_MOTOR_B, LOW);
}

void tras() {
  digitalWrite(DIR_MOTOR_A, LOW);
  analogWrite(DIR_MOTOR_B, VEL_DIR);

  analogWrite(ESQ_MOTOR_A, VEL_ESQ);
  digitalWrite(ESQ_MOTOR_B, LOW);
}

void esquerda() {
  analogWrite(DIR_MOTOR_A, VEL_DIR);
  digitalWrite(DIR_MOTOR_B, LOW);

  analogWrite(ESQ_MOTOR_A, VEL_ESQ);
  digitalWrite(ESQ_MOTOR_B, LOW);
}

void atualizarServo() {
  unsigned long agora = millis();

  if (!servoEstaAtivo) {
    if (agora - instanteInicioServo >= INTERVALO_SERVO_MS) {
      servoEstaAtivo = true;
      instanteInicioServo = agora;
      meuServo.write(ANGULO_SERVO_ATIVO);
    }
  } else {
    if (agora - instanteInicioServo >= DURACAO_SERVO_MS) {
      servoEstaAtivo = false;
      instanteInicioServo = agora; 
      meuServo.write(ANGULO_SERVO_REPOUSO);
    }
  }
}

void setup() {
  pinMode(DIR_MOTOR_A, OUTPUT);
  pinMode(DIR_MOTOR_B, OUTPUT);
  pinMode(ESQ_MOTOR_A, OUTPUT);
  pinMode(ESQ_MOTOR_B, OUTPUT);

  pinMode(SENSOR_PIN, INPUT);

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);

  meuServo.attach(SERVO_PIN);
  meuServo.write(ANGULO_SERVO_REPOUSO);

  instanteInicioServo = millis();

  digitalWrite(LED_VERDE, HIGH);
  digitalWrite(LED_VERMELHO, LOW);
  frente();
}

void loop() {
  atualizarServo();

  bool detetou = (digitalRead(SENSOR_PIN) == DETECAO_ATIVA);

  if (detetou) {
    digitalWrite(LED_VERMELHO, HIGH);
    digitalWrite(LED_VERDE, LOW);

    parar();
    delay(120);
    atualizarServo();

    tras();
    delay(TEMPO_RECUAR_MS);
    atualizarServo();

    parar();
    delay(120);
    atualizarServo();

    esquerda();
    delay(TEMPO_RODAR_ESQ_MS);
    atualizarServo();

    parar();
    delay(120);
    atualizarServo();
  } else {
    digitalWrite(LED_VERDE, HIGH);
    digitalWrite(LED_VERMELHO, LOW);
    frente();
  }
}
