
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x20, 16, 2);

const int botaoMais = 2;
const int botaoMenos = 3;

int velocidade = 0;

bool anteriorMais = HIGH;
bool anteriorMenos = HIGH;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(botaoMais, INPUT_PULLUP);
  pinMode(botaoMenos, INPUT_PULLUP);

  lcd.setCursor(0, 0);
  lcd.print("CARRINHO SMART");
}

void loop() {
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

  lcd.setCursor(0, 1);
  lcd.print("VEL: ");
  lcd.print(velocidade);
  lcd.print(" km/h   ");

  Serial.print("VELOCIDADE: ");
  Serial.println(velocidade);

  delay(100);
}
