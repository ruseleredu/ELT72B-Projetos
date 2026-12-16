
const int botoes[4] = {2, 3, 4, 5};
const int LED_VERMELHO = 6;
const int BUZZER = 7;
const int SENHA_OK = 10;


const int senha[4] = {0, 2, 1, 3};


int tentativa[4];
int posicao = 0;

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < 4; i++)
    pinMode(botoes[i], INPUT_PULLUP);

  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(SENHA_OK, OUTPUT);
}

void beep(int ms) {
  tone(BUZZER, 1000);
  delay(ms);
  noTone(BUZZER);
}

void acerto() {
  Serial.println("SENHA CORRETA");

  digitalWrite(SENHA_OK, HIGH);

  beep(150);
  delay(100);
  beep(150);
  delay(50);
  beep(100);

  delay(4600);

  digitalWrite(SENHA_OK, LOW);
  posicao = 0;
}

void erro() {
  Serial.println("SENHA INCORRETA");

  posicao = 0;

  for (int i = 0; i < 15; i++) {
    digitalWrite(LED_VERMELHO, HIGH);
    tone(BUZZER, 1500);
    delay(70);

    digitalWrite(LED_VERMELHO, LOW);
    noTone(BUZZER);
    delay(70);
  }
}


void verificaSenha() {
  bool correto = true;

  for (int i = 0; i < 4; i++) {
    if (tentativa[i] != senha[i]) {
      correto = false;
    }
  }

  if (correto) {
    acerto();
  } else {
    erro();
  }
}

void processaTecla(int i) {
  tentativa[posicao] = i;

  posicao++;

  beep(100);

  Serial.print("Botao registrado: ");
  Serial.println(i + 1);


  if (posicao == 4) {
    verificaSenha();
  }
}

void loop() {
  for (int i = 0; i < 4; i++) {

    if (digitalRead(botoes[i]) == LOW) {
      delay(30);

      if (digitalRead(botoes[i]) == LOW) {

        processaTecla(i);

        while (digitalRead(botoes[i]) == LOW);

        delay(30);
      }
    }
  }
}
