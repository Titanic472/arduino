#include <SoftwareSerial.h>

// Konfiguracja SoftwareSerial:
// Pin 2 Arduino (RX) łączy się z TX modułu Bluetooth
// Pin 3 Arduino (TX) łączy się z RX modułu Bluetooth
SoftwareSerial btSerial(2, 3); // RX, TX

void setup() {
  Serial.begin(9600);     // Monitor szeregowy (USB)
  btSerial.begin(9600);   // Komunikacja z modułem Bluetooth
  
  Serial.println("Odbiornik Bluetooth uruchomiony. Nasluchuje...");
}

void loop() {
  // Jeśli są jakieś dane do odebrania z Bluetooth
  if (btSerial.available()) {
    // Odczytaj wszystko aż do znaku nowej linii
    String text = btSerial.readStringUntil('\n');
    
    // Usuń ewentualne ukryte białe znaki z końca (jak \r)
    text.trim(); 
    
    // Jeśli tekst nie jest pusty, wypisz
    if (text.length() > 0) {
      Serial.print("Odebrano: ");
      Serial.println(text);
    }
  }
}