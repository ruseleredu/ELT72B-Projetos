# Controle térmico automático — Sistemas Digitais / UTFPR

## Descrição do Projeto

O circuito monitora a saída digital do sensor K275. Em temperatura normal, o LED verde permanece aceso. Quando o sensor indica calor, o LED vermelho e o buzzer são acionados. Se o alerta durar pelo menos dois segundos consecutivos, a ventoinha de 5 V é acionada pelo MOSFET IRLZ44N. Quando o sensor volta ao estado normal, a ventoinha e o alarme desligam.

O CI SN74HC00N implementa a função AND por meio de duas portas NAND: Y = A · B, em que A indica calor e B indica que o tempo mínimo foi atingido. Na simulação, uma chave deslizante representa a saída DO do sensor, e o motor DC representa a ventoinha. O limiar de temperatura é ajustado no trimpot do sensor, não no código.

![Diagrama de conexões reconstruído](./Controle_Termico.png)

## Links

[TinkerCAD](https://www.tinkercad.com/things/jcXnkKHLq6P-controle-termico-k275-e-sn74hc00n?sharecode=9YqtvcqbqlsiV6XvzPvZa8ed-kDUpK4IKSDu2t8HwOY)

[YouTube](https://youtu.be/SI4nTcrDv04?si=6ORHAwNgSKOJ_ieb)

## Fluxograma em Mermaid

```mermaid
stateDiagram-v2
    [*] --> Normal: Configurar pinos
    Normal: LED verde ligado; D7=0; D6=0
    Alerta: LED vermelho e buzzer; D7=1; D6=0
    Ventilando: LED vermelho, buzzer e ventoinha; D7=1; D6=1
    Normal --> Alerta: DO indica calor / iniciar contagem
    Alerta --> Normal: Sensor volta ao normal antes de 2 s
    Alerta --> Ventilando: Calor contínuo por 2 s
    Ventilando --> Normal: Sensor volta ao normal
```

## Código do Arduino

```cpp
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
```

## Lista de componentes

| Nome | Quantidade | Componente |
|---|---|---|
| U1 | 1 | Arduino Uno R3 |
| U2 | 1 | CI SN74HC00N (4 portas NAND) |
| S1 | 1 | Sensor K275 com saída digital DO |
| D1 | 1 | LED verde |
| D2 | 1 | LED vermelho |
| R1, R2 | 2 | Resistor 220 Ω |
| R3 | 1 | Resistor 150 Ω |
| R4 | 1 | Resistor 10 kΩ |
| BZ1 | 1 | Buzzer piezo passivo |
| Q1 | 1 | MOSFET IRLZ44N |
| D3 | 1 | Diodo Schottky 1N5819 |
| C1 | 1 | Capacitor cerâmico 100 nF |
| M1 | 1 | Ventoinha 5 V |
| PS1 | 1 | Fonte externa 5 V |
| PB1 | 1 | Protoboard |
| J | Diversos | Fios jumper |

## Funcionamento e testes

| Condição | Verde | Vermelho | Buzzer | Ventoinha |
|---|---|---|---|---|
| Normal | Ligado | Desligado | Desligado | Desligada |
| Calor por menos de 2 s | Desligado | Ligado | Ligado | Desligada |
| Calor contínuo por 2 s ou mais | Desligado | Ligado | Ligado | Ligada |
| Retorno ao normal | Ligado | Desligado | Desligado | Desligada |

Esses são os resultados esperados conforme o guia. A equipe informou que apresentou o projeto ao professor. O vídeo foi fornecido pela equipe.

## Observações sobre os arquivos

O PDF e o PNG são diagramas de conexões reconstruídos com base no Guia_Montagem_K275_SN74HC00N.pdf (08/12/2026), não exportações do Tinkercad. O arquivo .ino foi reconstruído a partir do funcionamento e das ligações documentadas; não foi possível recuperar o código original nem verificar o conteúdo do vídeo ou executar a simulação nesta preparação. Antes da entrega, compare o código e as conexões com a versão efetivamente apresentada. Se a saída DO do módulo for ativa em HIGH, altere `nivelQuente` para HIGH. O guia original está incluído como referência de bancada.
