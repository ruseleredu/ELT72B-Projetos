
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
