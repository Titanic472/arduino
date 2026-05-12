#include <SoftwareSerial.h>
#include <Servo.h>

// Ustawienie pinow: RX na D2 (podlacz do TX modulu), TX na D3 (podlacz do RX modulu)
SoftwareSerial btSerial(2, 3); 

Servo steeringServo;
int currentAngle = 90; // Zmienna przechowująca aktualny kąt serwa (90 = środek)
const int angleStep = 10; // Krok o jaki zmienia się kąt przy skręcaniu

void setup() {
  Serial.begin(9600);
  btSerial.begin(9600);
  
  // Konfiguracja serwa na pinie 9
  steeringServo.attach(9);
  steeringServo.write(currentAngle); // Ustawienie na prosto przy starcie
}

void loop() {
  if (btSerial.available()) {
    char data = btSerial.read();
    Serial.print("Odebrano komende: ");
    Serial.println(data);
    
    // Instrukcja switch obsługująca komendy z aplikacji
    switch (data) {
      case 'F':
        driveForward();
        break;
        
      case 'B':
        driveBackward();
        break;
        
      case 'L':
        // Zmniejszamy kąt skrętu (w lewo)
        currentAngle -= angleStep;
        if (currentAngle < 0) currentAngle = 0; // Zabezpieczenie przed przekroczeniem limitu
        steeringServo.write(currentAngle);
        break;
        
      case 'R':
        // Zwiększamy kąt skrętu (w prawo)
        currentAngle += angleStep;
        if (currentAngle > 180) currentAngle = 180; // Zabezpieczenie limitu
        steeringServo.write(currentAngle);
        break;
        
      case 'C':
        // Wyśrodkowanie
        currentAngle = 90;
        steeringServo.write(currentAngle);
        break;
        
      default:
        // Opcjonalnie: zignoruj inne znaki (np. białe znaki \r, \n wysyłane przez aplikację)
        break;
    }
  }
}

// ==========================================
// FUNKCJE DO UZUPEŁNIENIA (STEROWANIE NAPĘDEM)
// ==========================================

void driveForward() {
  Serial.println("Silniki: DO PRZODU");
  // Tutaj dodaj kod wysyłający sygnał do płytki napędowej (np. digitalWrite/analogWrite)
  // ...
}

void driveBackward() {
  Serial.println("Silniki: DO TYLU");
  // Tutaj dodaj kod wysyłający sygnał do płytki napędowej
  // ...
}

// Warto dodać również funkcję zatrzymującą silniki
void stopMotors() {
  Serial.println("Silniki: STOP");
  // ...
}