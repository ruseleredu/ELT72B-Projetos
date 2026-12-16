## Descrição do Projeto

Lançador de projetil utilizando componentes eletrônicos.

![TinkerCAD](./GRUPO G.png)

## Links
[TinkerCAD](https://www.tinkercad.com/things/jl7UDDmszb0-grupo-g)

[YouTube](https://youtube.com/shorts/x4eiJzIgP7w?feature=share)

## Fluxograma em Mermaid

- https://mermaid.live/
- [State diagrams](https://mermaid.js.org/syntax/stateDiagram.html)

```mermaid
flowchart TD
    %% FLUXO PRINCIPAL
    Start(["Início"]) --> Setup["<b>setup()</b><br/>Serial.begin(9600)<br/>Configura pinos Botões, LEDs e Sensores<br/>Inicializa LCD (16x2) e Servo"]
    Setup --> SelInit["selecionarAngulo(indiceAtual = 1)<br/>Move servo para 45°, acende LED<br/>Exibe tela padrão no LCD"]
    SelInit --> LoopStart(["<b>Início loop()</b>"])

    %% SUB-ROTINA: PROCESSAR BOTOES
    LoopStart --> BtnCheck{"millis() - ultimoBotaoMs<br/>< 200ms (Debounce)?"}
    BtnCheck -- "Sim" --> SensorSwitch
    BtnCheck -- "Não" --> BtnLoop{"Algum botão (i) pressionado (LOW)<br/>e diferente do ângulo atual?"}
    
    BtnLoop -- "Não" --> SensorSwitch
    BtnLoop -- "Sim" --> BtnAct["ultimoBotaoMs = millis()<br/>selecionarAngulo(i)<br/><i>Move servo, atualiza LEDs,<br/>estado = AGUARDANDO_ENTRADA</i>"]
    BtnAct --> SensorSwitch

    %% SUB-ROTINA: PROCESSAR SENSORES (MAQUINA DE ESTADOS)
    SensorSwitch{"<b>processarSensores()</b><br/>Qual o estado atual?"}

    %% ESTADO 1: AGUARDANDO_ENTRADA
    SensorSwitch -- "AGUARDANDO_ENTRADA" --> Foto1{"PINO_FOTO_1 == LOW?"}
    Foto1 -- "Não" --> LoopEnd
    Foto1 -- "Sim" --> IniciaLeitura["inicioPassagemUs = micros()<br/>estado = AGUARDANDO_SAIDA<br/>LCD: 'LENDO PASSAGEM..'"]
    IniciaLeitura --> LoopEnd

    %% ESTADO 2: AGUARDANDO_SAIDA
    SensorSwitch -- "AGUARDANDO_SAIDA" --> CalcDt["dtUs = micros() - inicioPassagemUs"]
    CalcDt --> Foto2{"PINO_FOTO_2 == LOW<br/>e dtUs > 0?"}
    Foto2 -- "Sim" --> CalcV0["<b>exibirResultado(dtUs)</b><br/>v0 = DISTANCIA / (dtUs / 1e6)<br/>Mostra Ângulo e V0 no LCD/Serial<br/>inicioResultadoMs = millis()<br/>estado = EXIBINDO_RESULTADO"]
    CalcV0 --> LoopEnd

    Foto2 -- "Não" --> Timeout{"dtUs > 2.000.000 us<br/>(Timeout)?"}
    Timeout -- "Não" --> LoopEnd
    Timeout -- "Sim" --> ResetTimeout["estado = AGUARDANDO_ENTRADA<br/>exibirPadrao()"]
    ResetTimeout --> LoopEnd

    %% ESTADO 3: EXIBINDO_RESULTADO
    SensorSwitch -- "EXIBINDO_RESULTADO" --> TempoRes{"millis() - inicioResultadoMs<br/>>= 3000ms?"}
    TempoRes -- "Não" --> LoopEnd
    TempoRes -- "Sim" --> ResetRes["estado = AGUARDANDO_ENTRADA<br/>exibirPadrao()"]
    ResetRes --> LoopEnd

    LoopEnd(["Fim da iteração"]) --> LoopStart
    

## Código do Arduino

```c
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

## Lista de componentes

| Nome | Quantidade | Componente |
|---|---|---|
| SERVO1 | 1 | Posicional Micro servo |
| M2 | 1 |  Motor CC |
| R1, R2 | 2 |  Fotorresistor |
| R3, R4 | 2 | 10 kΩ Resistor |
| 2 | 1 |  Placa de ensaio pequena |
| S1, S2, S3 | 3 |  Botão |
| P1 | 1 | 5 , 4.699999999999999  Fonte de energia |
| U3 | 1 |  LCD 16 x 2 |
| S4 | 1 |  Interruptor deslizante |
| U1 | 1 |  Arduino Uno R3 |
| R5, R7, R8, R9 | 4 | 220 Ω Resistor |
| D1, D2, D3 | 3 | Vermelho LED |