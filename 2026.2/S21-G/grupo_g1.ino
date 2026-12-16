#include <LiquidCrystal.h>
#include <Servo.h>

const uint8_t PINO_RS = 13, PINO_E = 8;
const uint8_t PINO_D4 = 4, PINO_D5 = 5, PINO_D6 = 6, PINO_D7 = 7;
const uint8_t PINO_SERVO = 9;
const uint8_t PINO_FOTO_1 = 2;
const uint8_t PINO_FOTO_2 = 3;

const uint8_t NUM_ANGULOS = 3;
const int     ANGULOS[NUM_ANGULOS] = {30, 45, 60};
const uint8_t BOTOES[NUM_ANGULOS]  = {10, 11, 12};
const uint8_t LEDS[NUM_ANGULOS]    = {A0, A1, A2};

const float         DISTANCIA_SENSORES = 0.05;  // m
const unsigned long TEMPO_DEBOUNCE_MS  = 200;
const unsigned long TEMPO_RESULTADO_MS = 3000;
const unsigned long TIMEOUT_SAIDA_US   = 2000000UL;

enum Estado { AGUARDANDO_ENTRADA, AGUARDANDO_SAIDA, EXIBINDO_RESULTADO };

LiquidCrystal lcd(PINO_RS, PINO_E, PINO_D4, PINO_D5, PINO_D6, PINO_D7);
Servo servoAngulo;

uint8_t indiceAtual = 1;
Estado estado = AGUARDANDO_ENTRADA;
unsigned long ultimoBotaoMs = 0;
unsigned long inicioPassagemUs = 0;
unsigned long inicioResultadoMs = 0;

void exibirPadrao() {
  lcd.clear();
  lcd.print("ANGULO: ");
  lcd.print(ANGULOS[indiceAtual]);
  lcd.print(" DEG");
  lcd.setCursor(0, 1);
  lcd.print("SISTEMA PRONTO!");
}

void selecionarAngulo(uint8_t indice) {
  indiceAtual = indice;
  servoAngulo.write(ANGULOS[indice]);

  for (uint8_t i = 0; i < NUM_ANGULOS; i++) {
    digitalWrite(LEDS[i], i == indice ? HIGH : LOW);
  }

  estado = AGUARDANDO_ENTRADA;
  exibirPadrao();

  Serial.print("[");
  Serial.print(millis() / 1000.0, 2);
  Serial.print("s] Novo angulo: ");
  Serial.println(ANGULOS[indice]);
}

void processarBotoes() {
  if (millis() - ultimoBotaoMs < TEMPO_DEBOUNCE_MS) return;

  for (uint8_t i = 0; i < NUM_ANGULOS; i++) {
    if (digitalRead(BOTOES[i]) == LOW && i != indiceAtual) {
      ultimoBotaoMs = millis();
      selecionarAngulo(i);
      return;
    }
  }
}

void exibirResultado(unsigned long dtUs) {
  float v0 = DISTANCIA_SENSORES / (dtUs / 1000000.0);

  lcd.clear();
  lcd.print("ANG: ");
  lcd.print(ANGULOS[indiceAtual]);
  lcd.print(" deg");
  lcd.setCursor(0, 1);
  lcd.print("V0: ");
  lcd.print(v0, 2);
  lcd.print(" m/s");

  Serial.print("dt: ");
  Serial.print(dtUs);
  Serial.print(" us | v0: ");
  Serial.print(v0, 3);
  Serial.println(" m/s");

  inicioResultadoMs = millis();
  estado = EXIBINDO_RESULTADO;
}

void processarSensores() {
  switch (estado) {
    case AGUARDANDO_ENTRADA:
      if (digitalRead(PINO_FOTO_1) == LOW) {
        inicioPassagemUs = micros();
        estado = AGUARDANDO_SAIDA;
        lcd.setCursor(0, 1);
        lcd.print("LENDO PASSAGEM..");
      }
      break;

    case AGUARDANDO_SAIDA: {
      unsigned long dtUs = micros() - inicioPassagemUs;
      if (digitalRead(PINO_FOTO_2) == LOW && dtUs > 0) {
        exibirResultado(dtUs);
      } else if (dtUs > TIMEOUT_SAIDA_US) {
        estado = AGUARDANDO_ENTRADA;
        exibirPadrao();
      }
      break;
    }

    case EXIBINDO_RESULTADO:
      if (millis() - inicioResultadoMs >= TEMPO_RESULTADO_MS) {
        estado = AGUARDANDO_ENTRADA;
        exibirPadrao();
      }
      break;
  }
}

void setup() {
  Serial.begin(9600);

  for (uint8_t i = 0; i < NUM_ANGULOS; i++) {
    pinMode(BOTOES[i], INPUT_PULLUP);
    pinMode(LEDS[i], OUTPUT);
  }
  pinMode(PINO_FOTO_1, INPUT);
  pinMode(PINO_FOTO_2, INPUT);

  lcd.begin(16, 2);
  servoAngulo.attach(PINO_SERVO);
  selecionarAngulo(indiceAtual);

  Serial.println("LANCADOR DE PROJETEIS - PRONTO");
}

void loop() {
  processarBotoes();
  processarSensores();
}