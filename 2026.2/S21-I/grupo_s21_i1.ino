// Pinos (o indice i liga botao i, LED i e tom i)
const byte PINO_LED[4]   = {8, 9, 10, 11};
const byte PINO_BOTAO[4] = {2, 3, 4, 5};   // Q dos flip-flops
const byte PINO_CLR      = 6;
const byte PINO_BUZZER   = 12;

const unsigned int TOM[4] = {330, 277, 220, 165};   // Hz de cada cor

// Parametros do jogo
const byte NIVEL_MAX = 100;
const unsigned long TEMPO_RESPOSTA = 3000;   // ms por botao
const unsigned int DURACAO_INICIAL = 500;    // ms de cada LED no nivel 1
const unsigned int DURACAO_MINIMA  = 150;
const unsigned long TEMPO_ESTAVEL  = 50;     // ms com Q = 0 para considerar o botao solto

byte sequencia[NIVEL_MAX];
byte nivel = 0;

// ---------------- Hardware ----------------

// Indice do botao com Q = 1, ou -1 se nenhum
int lerBotao() {
  for (byte i = 0; i < 4; i++) {
    if (digitalRead(PINO_BOTAO[i]) == HIGH) return i;
  }
  return -1;
}

// Pulso LOW em CLR zera os flip-flops
void pulsoClr() {
  digitalWrite(PINO_CLR, LOW);
  delayMicroseconds(10);
  digitalWrite(PINO_CLR, HIGH);
}

// Zera os flip-flops e espera o botao ser solto (evita bounce)
void limparFlipFlops() {
  unsigned long t0 = millis();
  while (millis() - t0 < TEMPO_ESTAVEL) {
    pulsoClr();
    if (lerBotao() >= 0) t0 = millis();
  }
}

void acender(byte i, unsigned int duracao) {
  digitalWrite(PINO_LED[i], HIGH);
  tone(PINO_BUZZER, TOM[i]);
  delay(duracao);
  noTone(PINO_BUZZER);
  digitalWrite(PINO_LED[i], LOW);
}

void todosLeds(bool estado) {
  for (byte i = 0; i < 4; i++) digitalWrite(PINO_LED[i], estado);
}

// Retorna o botao apertado (0..3) ou -1 se o tempo esgotar
int esperarBotao(unsigned long limite) {
  unsigned long inicio = millis();
  while (millis() - inicio < limite) {
    int b = lerBotao();
    if (b >= 0) return b;
  }
  return -1;
}

// ---------------- Efeitos ----------------
void animacaoInicio() {
  for (byte volta = 0; volta < 2; volta++)
    for (byte i = 0; i < 4; i++) acender(i, 100);
  delay(300);
}

void animacaoAcerto() { delay(250); }

void animacaoErro() {
  todosLeds(HIGH);
  tone(PINO_BUZZER, 90);
  delay(1200);
  noTone(PINO_BUZZER);
  todosLeds(LOW);
  delay(300);

  // Pontuacao: um piscar por nivel concluido
  byte pontos = (nivel > 0) ? nivel - 1 : 0;
  for (byte i = 0; i < pontos && i < 20; i++) {
    todosLeds(HIGH); delay(150);
    todosLeds(LOW);  delay(150);
  }
  delay(800);
}

void animacaoVitoria() {
  for (byte volta = 0; volta < 6; volta++)
    for (byte i = 0; i < 4; i++) acender(i, 60);
}

// ---------------- Logica ----------------

// Espera qualquer botao, com os LEDs acendendo em sequencia
void esperarInicio() {
  limparFlipFlops();
  byte led = 0;
  unsigned long ultimaTroca = 0;

  while (lerBotao() < 0) {
    if (millis() - ultimaTroca >= 600) {
      ultimaTroca = millis();
      todosLeds(LOW);
      digitalWrite(PINO_LED[led], HIGH);
      led = (led + 1) % 4;
    }
  }

  todosLeds(LOW);
  randomSeed(micros());   // momento do aperto = semente aleatoria
  limparFlipFlops();
  delay(300);
}

void novoJogo() {
  nivel = 0;
  esperarInicio();
  animacaoInicio();
}

// Fica mais rapido a cada nivel
unsigned int duracaoPasso() {
  int d = DURACAO_INICIAL - (int)nivel * 20;
  return (d < DURACAO_MINIMA) ? DURACAO_MINIMA : d;
}

void mostrarSequencia() {
  unsigned int d = duracaoPasso();
  for (byte i = 0; i < nivel; i++) {
    acender(sequencia[i], d);
    delay(d / 2);
  }
}

// true se o jogador repetiu a sequencia inteira
bool lerJogador() {
  limparFlipFlops();
  for (byte i = 0; i < nivel; i++) {
    int b = esperarBotao(TEMPO_RESPOSTA);
    if (b < 0) return false;
    acender(b, 250);
    limparFlipFlops();
    if (b != sequencia[i]) return false;
  }
  return true;
}

// ---------------- Arduino ----------------
void setup() {
  pinMode(PINO_CLR, OUTPUT);
  digitalWrite(PINO_CLR, HIGH);   // CLR inativo
  for (byte i = 0; i < 4; i++) {
    pinMode(PINO_LED[i], OUTPUT);
    pinMode(PINO_BOTAO[i], INPUT);
  }
  pinMode(PINO_BUZZER, OUTPUT);
  limparFlipFlops();              // Q comeca indefinido ao ligar
  novoJogo();
}

// Uma rodada: sorteia, mostra, jogador repete
void loop() {
  sequencia[nivel] = random(4);
  nivel++;

  delay(500);
  mostrarSequencia();

  if (lerJogador()) {
    if (nivel >= NIVEL_MAX) {
      animacaoVitoria();
      novoJogo();
    } else {
      animacaoAcerto();
    }
  } else {
    animacaoErro();
    novoJogo();
  }
}
