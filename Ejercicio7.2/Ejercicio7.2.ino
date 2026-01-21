#include <Stepper.h>
#include <TM1637Display.h>

// --- Configuración de Pines ---
// Motor Paso a Paso 28BYJ-48
const int STEPS_PER_REV = 2048;
const int IN1 = 8;
const int IN2 = 9;
const int IN3 = 10;
const int IN4 = 11;

// Sensor de Ultrasonidos HC-SR04
const int TRIG_PIN = 5;
const int ECHO_PIN = 6;

// Display TM1637
const int CLK_PIN = 2;
const int DIO_PIN = 3;

// Botón de control
const int BOTON_PIN = 12;

// --- Creación de Objetos ---
Stepper myStepper(STEPS_PER_REV, IN1, IN3, IN2, IN4);
TM1637Display display(CLK_PIN, DIO_PIN);

// --- Variable de Estado ---
bool persianaEstaArriba = true; // Estado inicial: la persiana está arriba.

void setup() {
  Serial.begin(9600);

  // Configurar motor
  myStepper.setSpeed(12); // Velocidad en RPM

  // Configurar sensor de ultrasonidos
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Configurar botón con resistencia pull-up interna
  pinMode(BOTON_PIN, INPUT_PULLUP);

  // Configurar display
  display.setBrightness(0x0a); // Brillo medio
  actualizarDisplay();
}

void loop() {
  // 1. Comprobar si el botón ha sido presionado
  if (digitalRead(BOTON_PIN) == LOW) {
    
    // 2. Decidir si subir o bajar según el estado actual
    if (persianaEstaArriba) {
      bajarPersiana();
    } else {
      subirPersiana();
    }
    
    // 3. Invertir el estado para la próxima pulsación
    persianaEstaArriba = !persianaEstaArriba;
    
    // 4. Actualizar lo que se ve en el display
    actualizarDisplay();
    
    // 5. Pequeña pausa para evitar rebotes y pulsaciones múltiples
    delay(200);
  }
}

//Funciones de Movimiento y Detección

void subirPersiana() {
  Serial.println("Iniciando subida...");
  // Dividimos la revolución en pequeños pasos para poder verificar el sensor
  for (int i = 0; i < STEPS_PER_REV; i += 8) {
    if (hayObstaculo()) {
      Serial.println("¡OBSTÁCULO detectado! Subida interrumpida.");
      // Como se interrumpió, el estado no ha cambiado realmente.
      persianaEstaArriba = false; // La persiana no llegó arriba
      return; // Salir de la función
    }
    myStepper.step(8); // Mover 8 pasos en sentido horario
  }
  Serial.println("Subida completada.");
}

void bajarPersiana() {
  Serial.println("Iniciando bajada...");
  // Dividimos la revolución en pequeños pasos para poder verificar el sensor
  for (int i = 0; i < STEPS_PER_REV; i += 8) {
    if (hayObstaculo()) {
      Serial.println("¡OBSTÁCULO detectado! Bajada interrumpida.");
      // Como se interrumpió, el estado no ha cambiado realmente.
      persianaEstaArriba = true; // La persiana no llegó abajo
      return; // Salir de la función
    }
    myStepper.step(-8); // Mover 8 pasos en sentido antihorario
  }
  Serial.println("Bajada completada.");
}

// --- Funciones Auxiliares ---

// Función para verificar si hay un obstáculo
bool hayObstaculo() {
  long duracion;
  int distancia;

  // Generar el pulso del Trigger
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Medir el pulso del Echo
  duracion = pulseIn(ECHO_PIN, HIGH, 25000); // Se añade un timeout de 25ms

  // Calcular la distancia
  distancia = duracion * 0.034 / 2;

  // Devolver true si hay un obstáculo a menos de 20cm
  if (distancia < 20 && distancia > 0) {
    return true;
  } else {
    return false;
  }
}

// Función para mostrar "UP" o "doWn" en el display
void actualizarDisplay() {
  display.clear();
  if (persianaEstaArriba) {
    // Mostrar "UP"
    uint8_t data[] = {0, SEG_A | SEG_B | SEG_C | SEG_F | SEG_E, SEG_A | SEG_B | SEG_G | SEG_E | SEG_D, 0}; // U, P
    display.setSegments(data);
  } else {
    // Mostrar "doWn" (d, o, W, n) para mejor legibilidad
    uint8_t data[] = {SEG_B | SEG_C | SEG_D | SEG_E | SEG_G, SEG_C | SEG_D | SEG_E | SEG_G, SEG_B | SEG_C | SEG_D | SEG_F | SEG_G, SEG_C | SEG_E | SEG_G};
    display.setSegments(data);
  }
}