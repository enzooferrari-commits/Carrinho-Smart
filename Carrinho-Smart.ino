
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD I2C
LiquidCrystal_I2C lcd(0x20, 16, 2);

// CONTROLE DE VELOCIDADE
const int botaoMais = 2;
const int botaoMenos = 3;

int velocidade = 0;

bool anteriorMais = HIGH;
bool anteriorMenos = HIGH;

// FAROIS AUTOMATICOS
const int ldr = A0;
const int farol1 = 6;
const int farol2 = 7;

bool escuro = false;

// SENSOR DE RE E BUZZER
const int trig = 9;
const int echo = 10;
const int buzzer = 8;

float distancia = -1;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(botaoMais, INPUT_PULLUP);
  pinMode(botaoMenos, INPUT_PULLUP);

  pinMode(farol1, OUTPUT);
  pinMode(farol2, OUTPUT);

  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(buzzer, OUTPUT);

  digitalWrite(trig, LOW);
  noTone(buzzer);

  lcd.setCursor(0, 0);
  lcd.print("CARRINHO SMART");

  Serial.println("Sistema iniciado");
}

// MEDICAO DA DISTANCIA
float medirDistancia() {
  digitalWrite(trig, LOW);
  delayMicroseconds(5);

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  unsigned long duracao =
    pulseIn(echo, HIGH, 30000UL);

  if (duracao == 0) {
    return -1;
  }

  return duracao * 0.0343 / 2.0;
}

void loop() {

  // CONTROLE DE VELOCIDADE
  bool mais = digitalRead(botaoMais);
  bool menos = digitalRead(botaoMenos);

  if (anteriorMais == HIGH && mais == LOW) {
    velocidade = min(200, velocidade + 5);
    delay(180);
  }

  if (anteriorMenos == HIGH && menos == LOW) {
    velocidade = max(0, velocidade - 5);
    delay(180);
  }

  anteriorMais = mais;
  anteriorMenos = menos;

  // PAINEL LCD
  lcd.setCursor(0, 1);
  lcd.print("VEL: ");
  lcd.print(velocidade);
  lcd.print(" km/h   ");

  // FAROIS AUTOMATICOS
  int luminosidade = analogRead(ldr);

  escuro = luminosidade < 500;

  digitalWrite(farol1, escuro ? HIGH : LOW);
  digitalWrite(farol2, escuro ? HIGH : LOW);

  // SENSOR DE RE
  distancia = medirDistancia();

  // MONITOR SERIAL
  Serial.println("----------------------");

  Serial.print("VELOCIDADE: ");
  Serial.print(velocidade);
  Serial.println(" km/h");

  Serial.print("FAROIS: ");
  Serial.println(escuro ? "LIGADOS" : "DESLIGADOS");

  Serial.print("DISTANCIA: ");

  if (distancia < 0) {
    Serial.println("SEM SINAL");
  } else {
    Serial.print(distancia);
    Serial.println(" cm");
  }

  // ALERTA SONORO BASICO
  if (distancia >= 0 && distancia <= 50) {

    tone(buzzer, 1500);
    Serial.println("BUZZER: LIGADO");

  } else {

    noTone(buzzer);
    Serial.println("BUZZER: DESLIGADO");
  }

  delay(300);
}
