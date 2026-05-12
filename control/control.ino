#include <SoftwareSerial.h>

// Konfiguracja SoftwareSerial: 
// Pin 2 Arduino (RX) łączy się z TX modułu Bluetooth
// Pin 3 Arduino (TX) łączy się z RX modułu Bluetooth
SoftwareSerial btSerial(2, 3); // RX, TX

void setup() {
  Serial.begin(9600);     // Monitor szeregowy (USB)
  btSerial.begin(9600);   // Komunikacja z modułem Bluetooth (domyślnie 9600 baud)
  
  Serial.println("Nadajnik Bluetooth uruchomiony");
}

void loop() {
  String text = "Hello World";
  
  // Wysyłanie przez Bluetooth (z dodaniem znaku nowej linii na końcu)
  btSerial.println(text); 
  
  // Informacja na monitorze PC
  Serial.print("Wyslano: ");
  Serial.println(text);
  
  delay(1000);
}