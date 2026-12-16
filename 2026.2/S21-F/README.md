## Descrição do Projeto

Aprenda a usar um botão e acender um LED usando Arduino.

![TinkerCAD](./Template.png)

## Links
[TinkerCAD](https://www.tinkercad.com/things/2rMeukOqzxp/editel?returnTo=%2Fdashboard&sharecode=OBWp4vSy4FRB1cyYDyqx__RhQECOg_jd3sAZ-dNyGFY)

[YouTube](https://youtube.com/shorts/aFkzrk4nYCU)

## Fluxograma em Mermaid

- https://mermaid.live/
- [State diagrams](https://mermaid.live/edit#pako:eNqNVM1y2jAQfpUdndoBU8w_bkmHQH5ISNopPcXkICwBmtpaurJTWoaH6fTUzvTYJ-DFOpKxm0wuPVmydr-_1WjHIhSSBWwZ45dozSmFj-M5zTUAwPBFONGH35HC-5fgeSdwGo5QL9UqI06wURoNCAkLTA9_pKnC9GxsQMKKsg0aePfh9ZsFvTqZaBUpTkBcC0xmUgqIMIFh_b7gOXXgo3CGlEpOoPGBQ4QUgJGfM6kjxYFQcMFhcISBeq3WLAFGDmAcTnREMpE6tXSuITh-K5WyeOyKz8KzrVoochSHX44jwmQTy9QtIEGTEqdZoaDsP3P957v3nDgoGEAdeHr4WSj0wA-c76HSgsP68B023Bg0YHH1UpKit3sLVgCeg-fBTCUO9yIcrjJOghNIiCW5dH8gPChut6eYcszxjdI8BpnkefuAWb5qQAWEXGCmIwkVMBjbOHKY0sSFI7vcSRNhvOYwGDzKWsFTgZdW4K1VYZsm4WjNE6uPCAPYKBNxymff3JYEE1d7Fd5JKofhspLAC4O-Kcuv8ivwjLWI5TocRlIL6YhAuOsBuXhlp8yPp0c_Je51PqxncZduprtC2wAa9aNxWzZ9TH9TeH5QKZLiT223_9m-ceW3_2v79rnt6RN5I1ZlK1KCBSllssoSSQm3W7az5XOWrmUi5yyAOSMpsq0nOH3yIoyR5myu96zKNlzfISYFBGG2WrNgyWMj3SELdmzLAr_frXV7frfTbTT7Xb_Vq7KvLPAarWat3m83Om2_2-z5zf6-yr45OL_WsD-arU6n3au32lUmhY3nJn9R3MOy_wvjKGHG)

```mermaid
stateDiagram-v2

    [*] --> Setup

    state Setup {
        S_PinMode2_Input: pinMode(Button, INPUT)
        S_PinMode10_Output: pinMode(LED, OUTPUT)       
        S_PinMode2_Input --> S_PinMode10_Output       
    }

    Setup --> Loop: Setup Completion

    state Loop {
        L_Start: Start
        L_ReadButton: digitalRead(Button) 
  
        L_LED_ON: digitalWrite(LED, HIGH)
        L_LED_OFF: digitalWrite(LED, LOW)
        L_Delay: delay(10)

        L_Start --> L_ReadButton

        L_ReadButton --> L_LED_ON: if (HIGH)
        L_ReadButton --> L_LED_OFF: else (LOW)

        L_LED_ON --> L_Delay: Delay a little bit
        L_LED_OFF --> L_Delay: Delay a little bit

        L_Delay --> L_Start: Loop continues

    }flowchart TD
    A([Início]) --> B[Configurar pinos de botões, LEDs e grupos OR;<br/>Iniciar randomSeed com A0]
    B --> C[Sortear nova cor: sequencia rodada = random 0..3]
    C --> D[Incrementar rodada: rodada++]
    D --> E[Exibir sequência completa com mostrarSequencia]
    E --> F{Para i = 0 até rodada - 1:<br/>Ainda há passos a conferir?}

    F -- Sim --> G[Aguardar e ler botão via lerBotao:<br/>sinal em grupo1 ou grupo2 + debounce + soltar botão]
    G --> H{escolha == sequencia i ?}

    H -- Não --> I[Chamar erro: piscar LEDs 3x]
    I --> J[Zerar rodada = 0 e aguardar 1s]
    J --> C

    H -- Sim --> K[Acender LED da cor escolhida: acender escolha]
    K --> F

    F -- Não --> L{rodada == 20 ?}
    L -- Sim --> M[Chamar vitoria: piscar LEDs 5x]
    M --> N[Zerar rodada = 0 e aguardar 1s]
    N --> C

    L -- Não --> C
```

## Código do Arduino

```c

// =================================
// JOGO SIMON SAYS
// Arduino Uno + CI 74HC32
// =================================

// Botoes
int botoes[4] = {2, 3, 4, 5};

// LEDs
// Vermelho, Amarelo, Azul, Verde
int leds[4] = {8, 9, 10, 11};

// Entradas das portas OR do CI
int grupo1 = 6;
int grupo2 = 7;

// Sequencia do jogo
int sequencia[20];
int rodada = 0;

// Acende uma cor
void acender(int cor) {
  digitalWrite(leds[cor], HIGH);
  delay(500);
  digitalWrite(leds[cor], LOW);
  delay(200);
}

// Mostra a sequencia
void mostrarSequencia() {
  delay(700);

  for (int i = 0; i < rodada; i++) {
    acender(sequencia[i]);
  }
}

// Aguarda o jogador apertar um botao
int lerBotao() {

  while (true) {

    // Verifica se algum grupo recebeu sinal do CI
    if (digitalRead(grupo1) == HIGH ||
        digitalRead(grupo2) == HIGH) {

      delay(40);

      for (int i = 0; i < 4; i++) {

        if (digitalRead(botoes[i]) == HIGH) {

          delay(40);

          if (digitalRead(botoes[i]) == HIGH) {

            // Espera soltar o botao
            while (digitalRead(botoes[i]) == HIGH) {
            }

            delay(40);

            return i;
          }
        }
      }
    }
  }
}

// Pisca todos os LEDs quando erra
void erro() {

  for (int j = 0; j < 3; j++) {

    for (int i = 0; i < 4; i++) {
      digitalWrite(leds[i], HIGH);
    }

    delay(300);

    for (int i = 0; i < 4; i++) {
      digitalWrite(leds[i], LOW);
    }

    delay(300);
  }
}

// Indicacao de vitoria
void vitoria() {

  for (int j = 0; j < 5; j++) {

    for (int i = 0; i < 4; i++) {
      digitalWrite(leds[i], HIGH);
    }

    delay(200);

    for (int i = 0; i < 4; i++) {
      digitalWrite(leds[i], LOW);
    }

    delay(200);
  }
}

// Configuracao inicial
void setup() {

  for (int i = 0; i < 4; i++) {
    pinMode(botoes[i], INPUT);
    pinMode(leds[i], OUTPUT);
  }

  pinMode(grupo1, INPUT);
  pinMode(grupo2, INPUT);

  randomSeed(analogRead(A0));
}

// Funcionamento principal
void loop() {

  // Sorteia uma nova cor
  sequencia[rodada] = random(0, 4);

  rodada++;

  // Mostra a sequencia ao jogador
  mostrarSequencia();

  // Confere cada resposta
  for (int i = 0; i < rodada; i++) {

    int escolha = lerBotao();

    // Verifica se acertou
    if (escolha != sequencia[i]) {

      erro();

      rodada = 0;

      delay(1000);

      return;
    }

    // Mostra a cor escolhida
    acender(escolha);
  }

  // Se completar 20 rodadas, vence
  if (rodada == 20) {

    vitoria();

    rodada = 0;

    delay(1000);
  }
}

```

## Lista de componentes

| Nome | Quantidade | Componente |
| --- | --- | --- |
| U1 | 1 | Arduino Uno R3 |
| S1, S2, S3, S5 | 4 | Botão |
| D1 | 1 | Vermelho LED |
| R1, R2, R9, R4 | 4 | 10 kΩ Resistor |
| D3 | 1 | Azul LED |
| D4 | 1 | Verde LED |
| 5 | 1 | Placa de ensaio |
| D5 | 1 | Amarelo LED |
| U3 | 1 | Porta quad OR |
| R5, R6, R7, R8 | 4 | 330 Ω Resistor |