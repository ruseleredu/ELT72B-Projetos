## Descrição do Projeto

Este projeto é um medidor visual de intensidade sonora montado com Arduino Uno, um sensor de som analógico e um display de 7 segmentos. O sistema capta o áudio do ambiente em tempo real e exibe o volume em uma escala numérica de 0 a 9, mantendo a leitura estável no visor mesmo diante de variações rápidas de som.


* Escala Visual de 0 a 9: O visor numérico apresenta o nível de intensidade do áudio em dez patamares distintos, indo do silêncio (0) ao pico máximo configurado (9).
* Leitura por Janela de Tempo: O sensor realiza medições contínuas em pequenos intervalos para identificar a amplitude entre o ponto mais baixo e o mais alto do som naquele instante, ignorando ruídos residuais do ambiente.
* Comportamento de Pico e Queda: O número exibido acompanha imediatamente qualquer aumento repentino de volume e recua gradualmente quando o som diminui, evitando que os dígitos pisquem de forma a não ser possível acompanhar.
* Monitoramento Serial: Além do display físico, o sistema envia continuamente os valores de pico e o nível atual para o computador via porta serial, permitindo acompanhar o comportamento das leituras durante os testes e principalmente para facilitar a calibração.


> **Observação sobre a Simulação vs. Montagem Física:** 
> No diagrama/simulação CAD (Tinkercad), pelo fato de não ter o sensor disponivel, o sensor de som foi substituído por um **potenciômetro** conectado à entrada analógica (`A0`), permitindo simular manualmente as variações de tensão e testar a resposta da escala de 0 a 9 no display. Na montagem física real, o sistema utiliza o **módulo sensor de som analógico (KY-038)** para captar o áudio do ambiente.



![TinkerCAD](./Grupo-S21-C.png)

## Links
[TinkerCAD](https://www.tinkercad.com/things/76o5KFGFUip-grupos21-c)

[YouTube](https://youtu.be/ajA_Z-mYCDo)

## Fluxograma em Mermaid

- https://mermaid.live/
- [State diagrams](https://mermaid.js.org/syntax/stateDiagram.html)

```mermaid
flowchart TD
    %% Estilo dos nós
    classDef inicio fill:#2e7d32,stroke:#1b5e20,color:#fff;
    classDef funcao fill:#1565c0,stroke:#0d47a1,color:#fff;
    classDef decisao fill:#ef6c00,stroke:#e65100,color:#fff;
    classDef processo fill:#37474f,stroke:#263238,color:#fff;

    Start([Início / Ligar Arduino]):::inicio --> Setup

    %% Bloco Setup
    subgraph Setup_Block ["setup()"]
        Setup["Configura pinos BCD (2, 3, 4, 5) como OUTPUT<br/>Inicia Serial.begin(9600)"]:::process
    end

    Setup --> LoopStart

    %% Bloco Loop Principal
    subgraph Loop_Block ["loop()"]
        LoopStart([Início do loop]):::funcao --> CallLer["Chama lerNivelBancada(picoBruto)"]:::process
        
        %% Sub-fluxo lerNivelBancada
        subgraph Ler_Block ["Função: lerNivelBancada()"]
            CallLer --> InitAmostra["inicio = millis()<br/>valorMax = 0 | valorMin = 1023"]:::process
            InitAmostra --> CheckJanela{"millis() - inicio < 50ms?"}:::decisao
            CheckJanela -- Sim --> ReadA0["amostra = analogRead(A0)<br/>Atualiza valorMax e valorMin"]:::process
            ReadA0 --> CheckJanela
            CheckJanela -- Não --> CalcNivel["picoBruto = valorMax - valorMin<br/>Limita entre RUIDO_MINIMO (2) e PICO_MAXIMO (12)<br/>Mapeia para nível de 0 a 9"]:::process
        end

        CalcNivel --> CheckPico{"nivelAtual >= nivelExibido?"}:::decisao
        
        %% Lógica de Peak Hold / Queda suave
        CheckPico -- Sim --> UpdateMax["nivelExibido = nivelAtual<br/>ultimaQueda = millis()"]:::process
        CheckPico -- Não --> CheckQueda{"millis() - ultimaQueda >= 120ms?"}:::decisao
        
        CheckQueda -- Sim --> CheckMaiorZero{"nivelExibido > 0?"}:::decisao
        CheckMaiorZero -- Sim --> DecNivel["nivelExibido--"]:::process
        CheckMaiorZero -- Não --> ResetTimerQueda["ultimaQueda = millis()"]:::process
        DecNivel --> ResetTimerQueda

        %% Convergência para enviarBCD
        UpdateMax --> CallBCD
        CheckQueda -- Não --> CallBCD
        ResetTimerQueda --> CallBCD

        %% Sub-fluxo enviarBCD
        subgraph BCD_Block ["Função: enviarBCD(nivelExibido)"]
            CallBCD["Limita dígito entre 0 e 9<br/>Extrai bits 0 a 3: (digito >> bit) & 1<br/>Escreve HIGH/LOW nos pinos 2, 3, 4 e 5"]:::process
        end

        CallBCD --> CheckSerial{"millis() - ultimoPrint >= 200ms?"}:::decisao
        CheckSerial -- Sim --> PrintSerial["ultimoPrint = millis()<br/>Imprime Pico e Nivel na Serial"]:::process
        CheckSerial -- Não --> LoopStart
        PrintSerial --> LoopStart
    end
```

## Código do Arduino

```c
#define MODO_TINKERCAD true

const int PINO_SENSOR = A0;
const int PINOS_BCD[4] = {2, 3, 4, 5};

const unsigned long JANELA_AMOSTRAGEM_MS = 50;
const unsigned long TEMPO_QUEDA_MS = 120;

int RUIDO_MINIMO = 2;
int PICO_MAXIMO = 12;

int nivelExibido = 0;
unsigned long ultimaQueda = 0;
unsigned long ultimoPrint = 0;

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(PINOS_BCD[i], OUTPUT);
  }
  Serial.begin(9600);
}

int lerNivelBancada(int &picoBruto) {
  unsigned long inicio = millis();
  int valorMax = 0;
  int valorMin = 1023;

  while (millis() - inicio < JANELA_AMOSTRAGEM_MS) {
    int amostra = analogRead(PINO_SENSOR);
    if (amostra > valorMax) valorMax = amostra;
    if (amostra < valorMin) valorMin = amostra;
  }

  picoBruto = valorMax - valorMin;
  int limitado = constrain(picoBruto, RUIDO_MINIMO, PICO_MAXIMO);
  return map(limitado, RUIDO_MINIMO, PICO_MAXIMO, 0, 9);
}

void enviarBCD(int digito) {
  digito = constrain(digito, 0, 9);
  for (int bit = 0; bit < 4; bit++) {
    digitalWrite(PINOS_BCD[bit], (digito >> bit) & 1);
  }
}

void loop() {
  int picoBruto = 0;
  int nivelAtual = lerNivelBancada(picoBruto);

  if (nivelAtual >= nivelExibido) {
    nivelExibido = nivelAtual;
    ultimaQueda = millis();
  } else if (millis() - ultimaQueda >= TEMPO_QUEDA_MS) {
    if (nivelExibido > 0) {
      nivelExibido--;
    }
    ultimaQueda = millis();
  }

  enviarBCD(nivelExibido);

  if (millis() - ultimoPrint >= 200) {
    ultimoPrint = millis();
    Serial.print("Pico: ");
    Serial.print(picoBruto);
    Serial.print(" | Nivel: ");
    Serial.println(nivelExibido);
  }
}
```

## Lista de componentes

| Name | Quantity | Component |
|---|---|---|
| U1 | 1 |  Arduino Uno R3 |
| UDecoder | 1 |  7-Segment Decoder |
| Digit1 | 1 | Cathode 7 Segment Display |
| Rpot2 | 1 | 10 kΩ Potentiometer/sensor KY-038 | 
| 1 | 1 |  Breadboard Small |
| R2, R3, R4, R5, R7, R9, R10 | 7 | 330 Ω Resistor |