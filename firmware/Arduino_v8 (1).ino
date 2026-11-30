// --- Pinos ---
const int led2 = 2;
const int led3 = 3;
const int led4 = 4;
const int led5 = 5;
const int PotenPin = A1;
const int AnalogPin = A0;

// --- Estado e Variáveis Globais ---
int limiar = 0;
char command1 = 0, command2 = 0;
char modoAquisicao = 'e';
unsigned long lastCommandTime = 0;
unsigned long lastPotenRead = 0;
const unsigned long PotenInterval = 250;

bool adquirir = false;
int intervalo = 0;
unsigned long lastmillis = 0;

// --- Variáveis para detecção de forma de onda ---
int outputValue = 0;
int maxValue = 0;
int minValue = 255;
unsigned long squareSum = 0;
unsigned long T1 = 0, T2 = 0;
int totalSamples = 0;

bool isAboveThreshold = false;
bool isSquareWave = false;
bool isSineWave = false;
bool isTriangleWave = false;

// --- Protótipos ---
void interpretarComando(char c1, char c2);
void adquirirSinal();
void detetarFormaEOnda();

// --- Setup ---
void setup() {
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
  pinMode(led5, OUTPUT);
  pinMode(PotenPin, INPUT);
  pinMode(AnalogPin, INPUT);
  Serial.begin(115200);
}

// --- Loop Principal ---
void loop() {
  // Leitura de comandos
  if (Serial.available() > 0) {
    command1 = command2;
    command2 = Serial.read();
    interpretarComando(command1, command2);
    lastCommandTime = millis();
  }

  // Aquisição ativa
  if (adquirir && (millis() - lastmillis >= intervalo)) {
    adquirirSinal();
    detetarFormaEOnda();
    lastmillis = millis();
  }

  // Atualização do limiar (4 S/s)
  if (millis() - lastPotenRead >= PotenInterval) {
    int potValue = analogRead(PotenPin);
    limiar = map(potValue, 0, 1023, 0, 255);
    lastPotenRead = millis();
  }
}

// --- Interpretação de Comandos ---
void interpretarComando(char c1, char c2) {
  switch (c2) {
    case 'a': intervalo = 500; adquirir = true; modoAquisicao = 'a'; break;
    case 'b': intervalo = 10;  adquirir = true; modoAquisicao = 'b'; break;
    case 'c': intervalo = 2;   adquirir = true; modoAquisicao = 'c'; break;
    case 'd': intervalo = 1;   adquirir = true; modoAquisicao = 'd'; break;
    case 'e': adquirir = false; modoAquisicao = 'e'; break;
  }

if (c1 == 'l') limiar = c2;
  // Controle dos LEDs
  if (c2 == '1') {
    if (c1 == 'f') digitalWrite(led2, HIGH);
    if (c1 == 'g') digitalWrite(led3, HIGH);
    if (c1 == 'h') digitalWrite(led4, HIGH);
    if (c1 == 'i') digitalWrite(led5, HIGH);
  }
  if (c2 == '0') {
    if (c1 == 'f') digitalWrite(led2, LOW);
    if (c1 == 'g') digitalWrite(led3, LOW);
    if (c1 == 'h') digitalWrite(led4, LOW);
    if (c1 == 'i') digitalWrite(led5, LOW);
  }
}

// --- Aquisição de Sinal ---
void adquirirSinal() {
  int valor = analogRead(AnalogPin);
  outputValue = map(valor, 0, 1023, 0, 255);
  //Serial.println(outputValue);
  //Serial.write(outputValue);
}

// --- Detecção de Forma de Onda ---
void detetarFormaEOnda() {
  totalSamples++;

  // Update min, max, and square sum
  if (outputValue > maxValue) {
    maxValue = outputValue;

  }
  if (outputValue < minValue) minValue = outputValue;
  squareSum += (unsigned long)outputValue * outputValue;

  // Detect rising threshold crossing
  if (!isAboveThreshold && outputValue >= limiar) {
    isAboveThreshold = true;
    T2 = millis();
    //String message = "T2" + String(T2);
    //Serial.println(message);
    //String message2 = "T1" + String(T1);
    //Serial.println(message2);
    unsigned long periodo = T2 - T1;

    if (periodo > 0) {

      float freq = 1000.0 / periodo;
      float mean = (maxValue + minValue) / 2.0;
      float amplitude = (maxValue - minValue) / 2.0;
      //String meanp = "MEAN" + String(mean);
      //Serial.println(meanp);
      // Serial.println((float)squareSum);
      // Serial.println(totalSamples);
      float meanSquares = (float)squareSum / totalSamples;
      float RMS = sqrt(meanSquares);
      float RMS_AC = sqrt((RMS * RMS) - (mean * mean)); //para tirar o offset
      float relacao = RMS_AC / amplitude;

      // Print ratio value
      // Serial.print("Relacao: ");
      //Serial.println(relacao, 4);

      // Detect and print waveform type
      if (relacao >= 0.954) {
        isSquareWave = true;
        //Serial.println("Forma de onda: QUADRADA");
        digitalWrite(led2, HIGH);
        digitalWrite(led3, LOW);
        digitalWrite(led4, LOW);
        digitalWrite(led5, LOW);
      } else if (relacao >= 0.665 && relacao < 0.85) {
        isSineWave = true;
       // Serial.println("Forma de onda: SENOIDAL");
        digitalWrite(led3, HIGH);
        digitalWrite(led2, LOW);
        digitalWrite(led4, LOW);
        digitalWrite(led5, LOW);
      } else if (relacao >= 0.43 && relacao < 0.66) {
        isTriangleWave = true;
        //Serial.println("Forma de onda: TRIANGULAR");
        digitalWrite(led4, HIGH);
        digitalWrite(led3, LOW);
        digitalWrite(led2, LOW);
        digitalWrite(led5, LOW);
      } else {
        //Serial.println("Forma de onda: NAO IDENTIFICADA");
        digitalWrite(led5, HIGH);
        digitalWrite(led3, LOW);
        digitalWrite(led4, LOW);
        digitalWrite(led2, LOW);
      }

      // Reset for next cycle
      T1 = T2;
      maxValue = 0;
      minValue = 255;
      squareSum = 0;
      totalSamples = 0;
      mean=0;
      meanSquares=0;

      // Clear flags
      isSquareWave = false;
      isSineWave = false;
      isTriangleWave = false;
    }
  }

  // Detect falling threshold crossing
  if (isAboveThreshold && outputValue <= limiar) {
    isAboveThreshold = false;
  }
}
