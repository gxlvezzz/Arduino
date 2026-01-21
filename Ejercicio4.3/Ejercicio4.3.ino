const int ledPin = 9;      // Usamos el pin 9, que es PWM
const int potPin = A0;     // Pin del potenciómetro

int potValue = 0;        // Valor del potenciómetro (0-1023)
int ledBrightness = 0;   // Valor de brillo para el LED (0-255)
float voltaje = 0.0;     // Variable para guardar el valor de la tensión

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600); // Para ver los valores
}

void loop() {
  // 1. Leer el valor del potenciómetro (0-1023)
  potValue = analogRead(potPin);

  // Se añade el cálculo del voltaje
  voltaje = potValue * (5.0 / 1023.0);

  // 2. Mapear/Convertir el rango
  // Convierte el valor 'potValue' del rango 0-1023 al rango 0-255
  ledBrightness = map(potValue, 0, 1023, 0, 255);

  // 3. Establecer el brillo del LED
  analogWrite(ledPin, ledBrightness);

  // 4. Imprimir en pantalla para ver la conversión
  Serial.print("Valor ADC (0-1023): ");
  Serial.print(potValue);
  Serial.print(" | Tensión: ");
  Serial.print(voltaje);
  Serial.print(" V | Valor LED (0-255): ");
  Serial.println(ledBrightness);

  delay(1000); // Pequeña pausa para no llenar la pantalla de datos
}