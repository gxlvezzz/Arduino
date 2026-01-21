// Incluimos la librería para el display de 7 segmentos
#include <TM1637Display.h>


// Pines para el sensor de ultrasonidos HC-SR04
const int trigPin = 9;
const int echoPin = 10;

// Pines para el display TM1637
const int CLK_PIN = 2;
const int DIO_PIN = 3;

// Array con los pines de los 4 LEDs indicadores
const int ledPins[] = {5, 6, 7, 8};
// Variable para saber cuántos LEDs hay en el array
const int numLeds = 4;

// Creamos el objeto para controlar nuestro display
TM1637Display display(CLK_PIN, DIO_PIN);


void setup() {
  // Configurar pines del sensor de ultrasonidos
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Configurar todos los pines de los LEDs como SALIDA
  for (int i = 0; i < numLeds; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  // Inicializar y configurar el display
  display.setBrightness(0x0f); // Brillo máximo
  display.clear(); // Limpiamos la pantalla al iniciar
}


void loop() {
  // 1. MEDIR LA DISTANCIA
  // Disparamos un pulso ultrasónico
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Medimos el tiempo que tarda en volver el eco en microsegundos
  long duration = pulseIn(echoPin, HIGH);

  // Calculamos la distancia en centímetros
  int distance = duration * 0.034 / 2;

  // 2. MOSTRAR LA DISTANCIA EN EL DISPLAY
  // Mostramos el valor, ocupando los 4 dígitos.
  display.showNumberDec(distance, false, 4, 0);

  // 3. CONTROLAR LOS LEDS SEGÚN LA DISTANCIA
  actualizarLeds(distance);

  // Esperamos un momento antes de la siguiente medición para dar estabilidad
  delay(200);
}


void actualizarLeds(int dist) {
  // Primero, apagamos todos los LEDs para reiniciar el indicador
  for (int i = 0; i < numLeds; i++) {
    digitalWrite(ledPins[i], LOW);
  }

  // Ahora, encendemos los que correspondan según la tabla de la práctica
  if (dist > 40) {
    // Distancia > 40 cm: se enciende 1 LED
    digitalWrite(ledPins[0], HIGH);
  } else if (dist > 30 && dist <= 40) {
    // 30 cm < Distancia <= 40 cm: se encienden 2 LEDs
    digitalWrite(ledPins[0], HIGH);
    digitalWrite(ledPins[1], HIGH);
  } else if (dist > 20 && dist <= 30) {
    // 20 cm < Distancia <= 30 cm: se encienden 3 LEDs
    digitalWrite(ledPins[0], HIGH);
    digitalWrite(ledPins[1], HIGH);
    digitalWrite(ledPins[2], HIGH);
  } else {
    // Distancia <= 20 cm: se encienden los 4 LEDs
    digitalWrite(ledPins[0], HIGH);
    digitalWrite(ledPins[1], HIGH);
    digitalWrite(ledPins[2], HIGH);
    digitalWrite(ledPins[3], HIGH);
  }
}