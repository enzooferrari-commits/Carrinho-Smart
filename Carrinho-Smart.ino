
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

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

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(botaoMais, INPUT_PULLUP);
  pinMode(botaoMenos, INPUT_PULLUP);

  pinMode(farol1, OUTPUT);
  pinMode(farol2, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.print("CARRINHO SMART");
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

  // MONITOR SERIAL
  Serial.print("VELOCIDADE: ");
  Serial.print(velocidade);
  Serial.println(" km/h");

  Serial.print("LUMINOSIDADE: ");
  Serial.println(luminosidade);

  Serial.print("FAROIS: ");
  Serial.println(escuro ? "LIGADOS" : "DESLIGADOS");

  delay(200);
}
