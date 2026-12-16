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