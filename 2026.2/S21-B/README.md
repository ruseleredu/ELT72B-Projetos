## Descrição do Projeto
Modelo base da lógica de controle de lotação com Arduino: dois displays de 7 segmentos de cátodo comum multiplexados por um CI CD4511, botões simulando sensores de entrada e saída e limitação de valores para evitar estouros.

[TinkerCAD](./GRUPOBS21.png)

## Links
[TinkerCAD](https://www.tinkercad.com/things/egjzyCzMSg8-arduino-cd4511-multiplexacao/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard%2Fdesigns%2Fall)

[YouTube](https://youtu.be/jYnpZ33-IHA)

## Fluxograma em Mermaid


- [LINK DO MERDAID CASO NÃO APAREÇA NA PARTE ABAIXO](https://mermaid.ai/app/projects/642a2793-9f91-4e4a-942e-4f5eb83ea89a/diagrams/dd257be2-3594-411a-88dd-ce082beb8564/share/invite/eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJkb2N1bWVudElEIjoiZGQyNTdiZTItMzU5NC00MTFhLTg4ZGQtY2UwODJiZWI4NTY0IiwiYWNjZXNzIjoiVmlldyIsInB1cnBvc2UiOiJzaGFyZS1pbnZpdGUiLCJpYXQiOjE3OTcxMDcyODYsImV4cCI6MTc5OTY5OTI4Nn0.Tr2PPYjsse832Poam-6MLJcO7ju2yCslNjvDOF6oe7w?entryPoint=share-modal)

```mermaid
flowchart TD
    subgraph Hardware["Hardware e Conexões"]
        B_ENT["Botão Entrada (Pino 2)<br/>INPUT_PULLUP (LOW = acionado)"]
        B_SAI["Botão Saída (Pino 3)<br/>INPUT_PULLUP (LOW = acionado)"]
        ARD["Arduino<br/>Variável: 'numero' (0 a 9)"]
        CD4511["CI CD4511<br/>Decodificador BCD -> 7 Segmentos<br/>Pinos 4, 5, 6, 7 (A0..A3)"]
        CAT13["Controle Cátodo Pino 13<br/>(HIGH = ativo / LOW = desligado)"]
        CAT12["Controle Cátodo Pino 12<br/>(HIGH = ativo / LOW = desligado)"]
        DISP1["Display 1 (Cátodo Comum)<br/>Vagas Ocupadas ('numero')"]
        DISP2["Display 2 (Cátodo Comum)<br/>Vagas Disponíveis ('9 - numero')"]
    end

    B_ENT -->|"Borda de descida (HIGH -> LOW)"| ARD
    B_SAI -->|"Borda de descida (HIGH -> LOW)"| ARD

    ARD -->|"Envia BCD (0..9)"| CD4511
    CD4511 -->|"Segmentos interligados em paralelo"| DISP1
    CD4511 -->|"Segmentos interligados em paralelo"| DISP2

    ARD -->|"Alterna cátodo"| CAT13
    ARD -->|"Alterna cátodo"| CAT12
    CAT13 -->|"Chaveia cátodo comum"| DISP1
    CAT12 -->|"Chaveia cátodo comum"| DISP2

    subgraph Logica["Lógica de Controle no loop()"]
        L1["Lê BTN_MAIS (Pino 2) e BTN_MENOS (Pino 3)"]
        L2{"BTN_MAIS pressionado<br/>(borda de descida)?"}
        L3{"numero < 9?"}
        L4["numero++ (trava no teto 9)"]
        L5{"BTN_MENOS pressionado<br/>(borda de descida)?"}
        L6{"numero > 0?"}
        L7["numero-- (trava no piso 0)"]
        L8["Atualiza ultimoEstadoMais e ultimoEstadoMenos"]
        L9["Etapa 1: Pino 13 = LOW, Pino 12 = HIGH<br/>Envia 'numero' ao CD4511 -> delay(10ms)"]
        L10["Etapa 2: Pino 12 = LOW, Pino 13 = HIGH<br/>Envia '9 - numero' ao CD4511 -> delay(10ms)"]

        L1 --> L2
        L2 -- "Sim" --> L3
        L2 -- "Não" --> L5
        L3 -- "Sim" --> L4 --> L5
        L3 -- "Não (já é 9)" --> L5

        L5 -- "Sim" --> L6
        L5 -- "Não" --> L8
        L6 -- "Sim" --> L7 --> L8
        L6 -- "Não (já é 0)" --> L8

        L8 --> L9 --> L10 --> L1
    end
```

## Código do Arduino

```c
// Saídas do CD4511
#define PinoA0 4
#define PinoA1 5
#define PinoA2 6
#define PinoA3 7

// Entradas dos botões
#define BTN_MAIS 2
#define BTN_MENOS 3

int numero = 0;

bool ultimoEstadoMais = HIGH;
bool ultimoEstadoMenos = HIGH;

void setup() {
  pinMode(PinoA0, OUTPUT);
  pinMode(PinoA1, OUTPUT);
  pinMode(PinoA2, OUTPUT);
  pinMode(PinoA3, OUTPUT);

  pinMode(13, OUTPUT);
  pinMode(12, OUTPUT);

  // Entradas com pull-up interno: solto = HIGH, pressionado = LOW
  pinMode(BTN_MAIS, INPUT_PULLUP);
  pinMode(BTN_MENOS, INPUT_PULLUP);
}

void loop() {
  bool leituraMais = digitalRead(BTN_MAIS);
  bool leituraMenos = digitalRead(BTN_MENOS);

  // Aumenta até o limite máximo de 9 (não volta para 0)
  if (leituraMais == LOW && ultimoEstadoMais == HIGH) {
    if (numero < 9) {
      numero++;
    }
  }

  // Diminui até o limite mínimo de 0 (não volta para 9)
  if (leituraMenos == LOW && ultimoEstadoMenos == HIGH) {
    if (numero > 0) {
      numero--;
    }
  }

  ultimoEstadoMais = leituraMais;
  ultimoEstadoMenos = leituraMenos;

  // Multiplexação dos displays
  digitalWrite(13, LOW);
  digitalWrite(12, HIGH);
  digito(numero);
  delay(10);

  digitalWrite(12, LOW);
  digitalWrite(13, HIGH);
  digito(9 - numero);
  delay(10);
}

void digito(int valor) {
  if (valor == 0) {
    digitalWrite(PinoA0, LOW);
    digitalWrite(PinoA1, LOW);
    digitalWrite(PinoA2, LOW);
    digitalWrite(PinoA3, LOW);
  } else if (valor == 1) {
    digitalWrite(PinoA0, HIGH);
    digitalWrite(PinoA1, LOW);
    digitalWrite(PinoA2, LOW);
    digitalWrite(PinoA3, LOW);
  } else if (valor == 2) {
    digitalWrite(PinoA0, LOW);
    digitalWrite(PinoA1, HIGH);
    digitalWrite(PinoA2, LOW);
    digitalWrite(PinoA3, LOW);
  } else if (valor == 3) {
    digitalWrite(PinoA0, HIGH);
    digitalWrite(PinoA1, HIGH);
    digitalWrite(PinoA2, LOW);
    digitalWrite(PinoA3, LOW);
  } else if (valor == 4) {
    digitalWrite(PinoA0, LOW);
    digitalWrite(PinoA1, LOW);
    digitalWrite(PinoA2, HIGH);
    digitalWrite(PinoA3, LOW);
  } else if (valor == 5) {
    digitalWrite(PinoA0, HIGH);
    digitalWrite(PinoA1, LOW);
    digitalWrite(PinoA2, HIGH);
    digitalWrite(PinoA3, LOW);
  } else if (valor == 6) {
    digitalWrite(PinoA0, LOW);
    digitalWrite(PinoA1, HIGH);
    digitalWrite(PinoA2, HIGH);
    digitalWrite(PinoA3, LOW);
  } else if (valor == 7) {
    digitalWrite(PinoA0, HIGH);
    digitalWrite(PinoA1, HIGH);
    digitalWrite(PinoA2, HIGH);
    digitalWrite(PinoA3, LOW);
  } else if (valor == 8) {
    digitalWrite(PinoA0, LOW);
    digitalWrite(PinoA1, LOW);
    digitalWrite(PinoA2, LOW);
    digitalWrite(PinoA3, HIGH);
  } else if (valor == 9) {
    digitalWrite(PinoA0, HIGH);
    digitalWrite(PinoA1, LOW);
    digitalWrite(PinoA2, LOW);
    digitalWrite(PinoA3, HIGH);
  }
}
```

## Lista de componentes
| Nome | Quantidade | Componente |
|---|---|---|
| U1 | 1 |  Arduino Uno R3 |
| 1 | 1 |  Placa de ensaio pequena |
| U2 | 1 |  Decodificador de sete segmentos |
| Digit4, Digit1 | 2 | Catódica Visor de sete segmentos |
| R1, R2 | 2 | 100 Ω Resistor |
| S1, S2 | 2 |  Botão |