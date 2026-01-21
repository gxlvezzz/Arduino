// Incluimos la librería para el control del display TM1637
#include <TM1637Display.h>
 
// Pines para la conexión del display TM1637
const int CLK_PIN = 2; // Pin CLK del display al pin digital 2
const int DIO_PIN = 3; // Pin DIO del display al pin digital 3

// Pines para los dos pulsadores
const int BOTON_H1_PIN = 4; // Pulsador para la Habitación 1
const int BOTON_H2_PIN = 5; // Pulsador para la Habitación 2

// Creamos el objeto 'display' para controlar el TM1637
TM1637Display display(CLK_PIN, DIO_PIN);

// Contadores para cada habitación, empiezan en 0
int contadorH1 = 0;
int contadorH2 = 0;

// Variable para saber si ya hemos empezado a contar
bool conteoIniciado = false;

void setup() {
  // Configurar la intensidad del brillo del display (0x0f es el máximo)
  display.setBrightness(0x0f);

  // Configurar los pines de los botones como ENTRADA con resistencia PULL-UP interna.
  // Esto significa que no necesitamos una resistencia externa para los botones.
  // El pin leerá HIGH cuando no esté pulsado y LOW cuando se pulse.
  pinMode(BOTON_H1_PIN, INPUT_PULLUP);
  pinMode(BOTON_H2_PIN, INPUT_PULLUP);
  
  // Llamamos a la función para mostrar el mensaje inicial "H1H2"
  mostrarMensajeInicial();
}

void loop() {
  // Leemos el estado de ambos botones
  int estadoBotonH1 = digitalRead(BOTON_H1_PIN);
  int estadoBotonH2 = digitalRead(BOTON_H2_PIN);

  // Comprobamos si se ha pulsado el botón de la Habitación 1 
  if (estadoBotonH1 == LOW) {
    // Si es la primera vez que se pulsa un botón, borramos el mensaje inicial
    if (!conteoIniciado) {
      conteoIniciado = true;
      display.clear();
    }
    contadorH1++; // Incrementamos el contador
    actualizarDisplay(); // Actualizamos la pantalla
    delay(250); // Pequeño retardo para evitar rebotes (debounce)
  }

  // Comprobamos si se ha pulsado el botón de la Habitación 2 (estado LOW)
  if (estadoBotonH2 == LOW) {
    // Si es la primera vez que se pulsa un botón, borramos el mensaje inicial
    if (!conteoIniciado) {
      conteoIniciado = true;
      display.clear();
    }
    contadorH2++; // Incrementamos el contador
    actualizarDisplay(); // Actualizamos la pantalla
    delay(250); // Pequeño retardo para evitar rebotes (debounce)
  }
}


// Función para mostrar el mensaje inicial "H1" y "H2"
void mostrarMensajeInicial() {
  // La librería no tiene la letra 'H'. Debemos crearla "a mano"
  // definiendo qué segmentos encender.
  uint8_t letra_H[] = { SEG_F | SEG_E | SEG_G | SEG_B | SEG_C }; // Segmentos para la 'H'
  
  // Mostramos 'H' en la primera posición (dígito 0)
  display.setSegments(letra_H, 1, 0);
  // Mostramos '1' en la segunda posición (dígito 1)
  display.showNumberDec(1, false, 1, 1);
  
  // Mostramos 'H' en la tercera posición (dígito 2)
  display.setSegments(letra_H, 1, 2);
  // Mostramos '2' en la cuarta posición (dígito 3)
  display.showNumberDec(2, false, 1, 3);
}

// Función para actualizar los contadores en el display
void actualizarDisplay() {
  // Mostramos el valor de contadorH1 en los dos primeros dígitos (posición 0)
  // El 'true' es para que muestre ceros a la izquierda (ej: 01, 02...)
  display.showNumberDec(contadorH1, true, 2, 0);
  
  // Mostramos el valor de contadorH2 en los dos últimos dígitos (posición 2)
  display.showNumberDec(contadorH2, true, 2, 2);
}