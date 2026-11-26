
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// =====================================
// 1. LCD I2C - PAINEL DO CARRINHO
// =====================================
LiquidCrystal_I2C lcd(0x20, 16, 2);

// =====================================
// 2. CONTROLE DE VELOCIDADE
// =====================================
const int botaoMais = 2;
const int botaoMenos = 3;

int velocidade = 0;
bool anteriorMais = HIGH;
bool anteriorMenos = HIGH;

unsigned long ultimoMais = 0;
unsigned long ultimoMenos = 0;

// =====================================
// 3. FAROIS AUTOMATICOS
// =====================================
const int ldr = A0;
const int farol1 = 6;
const int farol2 = 7;

bool escuro = false;
bool primeiraLeituraFarol = true;
bool farolAnterior = false;

// =====================================
// 4. SENSOR DE RE E BUZZER
// =====================================
const int trig = 9;
const int echo = 10;
const int buzzer = 8;

float distancia = -1;
float distanciaAnterior = -1;

int nivelAlerta = -1;
int nivelAnterior = -1;

// =====================================
// 5. TEMPOS DE ATUALIZACAO
// =====================================
const unsigned long tempoLCD = 500;
const unsigned long tempoFarol = 500;
const unsigned long tempoSensor = 300;

unsigned long ultimoLCD = 0;
unsigned long ultimoFarol = 0;
unsigned long ultimoSensor = 0;

// =====================================
// 6. CONFIGURACAO INICIAL
// =====================================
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

  Serial.println("=== CARRINHO SMART ===");
  Serial.println("Sistema iniciado");
}

// =====================================
// 7. MEDICAO DA DISTANCIA
// =====================================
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

// =====================================
// 8. CLASSIFICACAO DA DISTANCIA
// =====================================
int classificarDistancia(float d) {
  if (d < 0) return 0;
  if (d > 300) return 1;
  if (d > 200) return 2;
  if (d > 100) return 3;
  if (d > 50) return 4;
  if (d > 15) return 5;
  return 6;
}

// =====================================
// 9. FUNCIONAMENTO PRINCIPAL
// =====================================
void loop() {
  unsigned long agora = millis();

  // ---------------------------------
  // FUNCAO 1: VELOCIDADE
  // ---------------------------------
  bool mais = digitalRead(botaoMais);
  bool menos = digitalRead(botaoMenos);

  if (anteriorMais == HIGH &&
      mais == LOW &&
      agora - ultimoMais >= 180) {

    int nova = min(200, velocidade + 5);

    if (nova != velocidade) {
      velocidade = nova;

      Serial.print("VELOCIDADE: ");
      Serial.print(velocidade);
      Serial.println(" km/h");
    }

    ultimoMais = agora;
  }

  if (anteriorMenos == HIGH &&
      menos == LOW &&
      agora - ultimoMenos >= 180) {

    int nova = max(0, velocidade - 5);

    if (nova != velocidade) {
      velocidade = nova;

      Serial.print("VELOCIDADE: ");
      Serial.print(velocidade);
      Serial.println(" km/h");
    }

    ultimoMenos = agora;
  }

  anteriorMais = mais;
  anteriorMenos = menos;

  // ---------------------------------
  // FUNCAO 2: LCD I2C
  // ---------------------------------
  if (agora - ultimoLCD >= tempoLCD) {
    ultimoLCD = agora;

    lcd.setCursor(0, 1);
    lcd.print("VEL: ");
    lcd.print(velocidade);
    lcd.print(" km/h   ");
  }

  // ---------------------------------
  // FUNCAO 3: FAROIS AUTOMATICOS
  // ---------------------------------
  if (agora - ultimoFarol >= tempoFarol) {
    ultimoFarol = agora;

    int luminosidade = analogRead(ldr);
    escuro = luminosidade < 500;

    digitalWrite(farol1, escuro ? HIGH : LOW);
    digitalWrite(farol2, escuro ? HIGH : LOW);

    if (primeiraLeituraFarol ||
        escuro != farolAnterior) {

      Serial.print("FAROIS: ");
      Serial.println(
        escuro ? "LIGADOS" : "DESLIGADOS"
      );

      farolAnterior = escuro;
      primeiraLeituraFarol = false;
    }
  }

  // ---------------------------------
  // FUNCAO 4: SENSOR DE RE
  // ---------------------------------
  if (agora - ultimoSensor >= tempoSensor) {
    ultimoSensor = agora;

    distancia = medirDistancia();
    nivelAlerta = classificarDistancia(distancia);

    // Exibe somente quando muda o nivel
    if (nivelAlerta != nivelAnterior) {

      Serial.println("----------------------");
      Serial.print("SENSOR DE RE: ");

      switch (nivelAlerta) {
        case 0:
          Serial.println("SEM SINAL");
          break;
        case 1:
          Serial.println("AREA LIVRE");
          break;
        case 2:
          Serial.println("OBSTACULO DETECTADO");
          break;
        case 3:
          Serial.println("ATENCAO: APROXIMANDO");
          break;
        case 4:
          Serial.println("OBSTACULO PROXIMO");
          break;
        case 5:
          Serial.println("PERIGO: MUITO PROXIMO");
          break;
        case 6:
          Serial.println("PERIGO: PARE!");
          break;
      }

      Serial.print("BUZZER: ");

      switch (nivelAlerta) {
        case 0:
        case 1:
          Serial.println("DESLIGADO");
          break;
        case 2:
          Serial.println("APITOS LENTOS");
          break;
        case 3:
          Serial.println("APITOS MODERADOS");
          break;
        case 4:
          Serial.println("APITOS RAPIDOS");
          break;
        case 5:
          Serial.println("APITOS MUITO RAPIDOS");
          break;
        case 6:
          Serial.println("SOM CONTINUO");
          break;
      }

      nivelAnterior = nivelAlerta;
    }

    // Distancia atualiza quando varia 5 cm
    if (distancia < 0) {

      if (distanciaAnterior >= 0) {
        Serial.println("DISTANCIA: SEM LEITURA");
      }

      distanciaAnterior = -1;

    } else if (distanciaAnterior < 0 ||
               abs(distancia - distanciaAnterior) >= 5) {

      Serial.print("DISTANCIA: ");
      Serial.print(distancia);
      Serial.println(" cm");

      distanciaAnterior = distancia;
    }
  }

  // ---------------------------------
  // FUNCAO 5: BUZZER DE RE
  // ---------------------------------
  static bool apitando = false;
  static int nivelBuzzerAnterior = -1;
  static unsigned long ultimaTroca = 0;

  unsigned long pausa = 0;
  const unsigned long duracaoApito = 100;

  // Define o tempo entre apitos
  switch (nivelAlerta) {
    case 2:
      pausa = 1200;
      break;

    case 3:
      pausa = 700;
      break;

    case 4:
      pausa = 350;
      break;

    case 5:
      pausa = 120;
      break;

    default:
      pausa = 0;
      break;
  }

  // Reinicia buzzer quando muda o nivel
  if (nivelAlerta != nivelBuzzerAnterior) {

    noTone(buzzer);
    apitando = false;
    ultimaTroca = agora;

    nivelBuzzerAnterior = nivelAlerta;

    // Obstaculo a 15 cm ou menos
    if (nivelAlerta == 6) {

      tone(buzzer, 1800);
      apitando = true;

    }
    // Niveis com apitos intermitentes
    else if (nivelAlerta >= 2 &&
             nivelAlerta <= 5) {

      tone(buzzer, 1500);
      apitando = true;
    }
  }

  // Apitos de acordo com a distancia
  if (nivelAlerta >= 2 &&
      nivelAlerta <= 5) {

    if (apitando) {

      if (agora - ultimaTroca >= duracaoApito) {

        noTone(buzzer);
        apitando = false;
        ultimaTroca = agora;
      }

    } else {

      if (agora - ultimaTroca >= pausa) {

        tone(buzzer, 1500);
        apitando = true;
        ultimaTroca = agora;
      }
    }
  }

  // Nivel 0 e 1: buzzer desligado
  // Nivel 6: som continuo ate afastar
}
