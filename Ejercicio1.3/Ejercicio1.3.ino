// pines
const int ledPins[] = {2, 3, 4, 5, 6};
const int ledCount = sizeof(ledPins) / sizeof(ledPins[0]);
const int buttonPin = 7;

// variable para controlar la dirección en la que se encienden los LEDS
bool direccionNormal = true;


int estadoBotonActual = 0;   // Estado del botón


void setup() {
  for (int i = 0; i < ledCount; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
  
  pinMode(buttonPin, INPUT_PULLUP);
}

void loop() {
  // 1. Leemos el estado del botón
  estadoBotonActual = digitalRead(buttonPin);

  
  if (estadoBotonActual == HIGH) {
    
    // Al cumplirse, ejecutamos la secuencia UNA SOLA VEZ
    ejecutarSecuencia();
    
    // Invertimos la dirección para la siguiente pulsación
    direccionNormal = !direccionNormal;
  }

}

// La función de la secuencia no necesita cambios
void ejecutarSecuencia() {
  int retardo = 500;

  if (direccionNormal) {
    // IDA
    for (int i = 0; i < ledCount; i++) {
      digitalWrite(ledPins[i], HIGH);
      delay(retardo);
      digitalWrite(ledPins[i], LOW);
    }
    // VUELTA
    for (int i = ledCount - 2; i >= 0; i--) {
      digitalWrite(ledPins[i], HIGH);
      delay(retardo);
      digitalWrite(ledPins[i], LOW);
    }
  } else {
    // IDA (INVERSA)
    for (int i = ledCount - 1; i >= 0; i--) {
      digitalWrite(ledPins[i], HIGH);
      delay(retardo);
      digitalWrite(ledPins[i], LOW);
    }
    // VUELTA (INVERSA)
    for (int i = 1; i < ledCount; i++) {
      digitalWrite(ledPins[i], HIGH);
      delay(retardo);
      digitalWrite(ledPins[i], LOW);
    }
  }
}