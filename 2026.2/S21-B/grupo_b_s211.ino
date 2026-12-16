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