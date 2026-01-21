#include <DHT11.h>
#include <TM1637Display.h>

// Sensor DHT11
const int DHT11_PIN = 2;


// Display TM1637
const int CLK_PIN = 3;
const int DIO_PIN = 4;

// LEDs
const int LED_ROJO_PIN = 6;
const int LED_VERDE_PIN = 7;

// Límite de temperatura para la alarma
const int LIMITE_TEMPERATURA = 22;

// Creamos los objetos para el sensor y el display
DHT11 dht11(DHT11_PIN);
TM1637Display display(CLK_PIN, DIO_PIN);

void setup() {
  // Configurar los pines de los LEDs como SALIDA
  pinMode(LED_ROJO_PIN, OUTPUT);
  pinMode(LED_VERDE_PIN, OUTPUT);

  // Inicializar y configurar el display
  display.setBrightness(0x0f); // Brillo máximo
  display.clear(); // Limpiamos el display al iniciar
}

void loop() {
  // Variables para guardar los datos del sensor
  int temperatura = 0;
  int humedad = 0;

  // 1. LEER EL SENSOR
  int resultado = dht11.readTemperatureHumidity(temperatura, humedad);

  // Comprobamos si la lectura fue exitosa
  if (resultado == 0) {
    // 2. ACTUALIZAR EL DISPLAY
    // Mostramos la temperatura en los dos primeros dígitos
    display.showNumberDec(temperatura, false, 2, 0);
    // Mostramos la humedad en los dos últimos dígitos
    display.showNumberDec(humedad, false, 2, 2);

    // CONTROLAR LOS LEDS SEGÚN LA TEMPERATURA
    if (temperatura > LIMITE_TEMPERATURA) {
      // Si la temperatura supera el límite...
      digitalWrite(LED_ROJO_PIN, HIGH);  // Encendemos el LED rojo
      digitalWrite(LED_VERDE_PIN, LOW);   // Apagamos el LED verde
    } else {
      // Si la temperatura es normal o baja...
      digitalWrite(LED_ROJO_PIN, LOW);    // Apagamos el LED rojo
      digitalWrite(LED_VERDE_PIN, HIGH); // Encendemos el LED verde
    }
  }
  
  // Esperamos 2 segundos antes de la siguiente lectura.
  delay(2000);
}