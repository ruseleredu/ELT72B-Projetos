// Controle termico: K275 + SN74HC00N + Arduino Uno
// Versao reconstruida a partir do guia de montagem de 08/12/2026.
const byte sensor = 2;
const byte sinalCalor = 7;
const byte sinalTempo = 6;
const byte ledVerde = 8;
const byte ledVermelho = 9;
const byte buzzer = 10;
const byte nivelQuente = LOW;
const unsigned long atraso = 2000UL;
unsigned long inicio = 0;
bool alertaAnterior = false;

void setup() {
  pinMode(sensor, INPUT);
  pinMode(sinalCalor, OUTPUT);
  pinMode(sinalTempo, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledVermelho, OUTPUT);
  pinMode(buzzer, OUTPUT);
  digitalWrite(sinalCalor, LOW);
  digitalWrite(sinalTempo, LOW);
  digitalWrite(ledVerde, HIGH);
  digitalWrite(ledVermelho, LOW);
  noTone(buzzer);
}

void loop() {
  bool quente = digitalRead(sensor) == nivelQuente;
  if (quente && !alertaAnterior) {
    inicio = millis();
    tone(buzzer, 1000);
  } else if (!quente && alertaAnterior) {
    noTone(buzzer);
  }
  bool tempoAtingido = quente && (millis() - inicio >= atraso);
  digitalWrite(ledVerde, quente ? LOW : HIGH);
  digitalWrite(ledVermelho, quente ? HIGH : LOW);
  digitalWrite(sinalCalor, quente ? HIGH : LOW);
  digitalWrite(sinalTempo, tempoAtingido ? HIGH : LOW);
  alertaAnterior = quente;
  delay(10);
}
