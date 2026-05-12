#include <SoftwareSerial.h>
#include <Servo.h>

// --- KONFIGURACJA BLUETOOTH ---
// Ustawienie pinow: RX na D2 (podlacz do TX modulu), TX na D3 (podlacz do RX modulu)
SoftwareSerial btSerial(2, 3); 

// --- KONFIGURACJA SERWO (KIEROWNICA) ---
const int SERVO_CONTROL = 9;
Servo servo;

const int ROTATION_TIME = 150;
const int SERVO_OFFSET = 0;
int currentAngle = 90;            // Obecny kąt (90 = startowo prosto)
const int angleStep = 10;         // O ile stopni obraca się po jednym wciśnięciu 'L'/'R'
const int MAX_TURN_ANGLE = 45;    // Maksymalny wychył od centrum (90 +/- 45 -> zakres 45 do 135 stopni)

// --- KONFIGURACJA SILNIKA (NAPĘD) ---
const int SPEED_CONTROL = 6;                // PWM - predkosc silnika (ENA)
const int ROTATE_COUNTERCLOCKWISE = 7;      // Kierunek A (IN1)
const int ROTATE_CLOCKWISE = 8;             // Kierunek B (IN2)

// Zmienne predkosci i stanu silnika
int speed = 255;  // Prędkość do jazdy (0 - 255). Narazie na max dla testow.

void setup() {
  Serial.begin(9600);
  btSerial.begin(9600);
  
  // Konfiguracja osi kierownicy (Serwo)
  servo.attach(SERVO_CONTROL);
  servo.write(currentAngle); 
  
  // Konfiguracja pinow od silnika glownego
  pinMode(SPEED_CONTROL, OUTPUT); 
  pinMode(ROTATE_COUNTERCLOCKWISE, OUTPUT); 
  pinMode(ROTATE_CLOCKWISE, OUTPUT);
  
  // Na start silniki stoja w miejscu
  stopMotors(); 
  
  Serial.println("System gotowy. Oczekuje komend Bluetooth...");
}

void loop() {
  // Oczekujemy na komendy z aplikacji Android
  if (btSerial.available()) {
    char data = btSerial.read();
    Serial.print("Odebrano: ");
    Serial.println(data);
    
    switch (data) {
      
      // Jazda do przodu
      case 'F':
        driveForward();
        break;
        
      // Jazda do tyłu
      case 'B':
        driveBackward();
        break;
        
      // Zatrzymanie (Często wysyłane jako 'S' po puszczeniu przycisku gazu)  
      case 'S':
        stopMotors();
        break;
        
      // Skręt w lewo
      case 'L':
        // currentAngle -= angleStep;
        
        // // Zabezpieczenie przed przekroczeniem limitu MAX_TURN_ANGLE
        // if (currentAngle < (90 - MAX_TURN_ANGLE + SERVO_OFFSET)) {
        //   currentAngle = (90 - MAX_TURN_ANGLE) + SERVO_OFFSET;
        // }
        servo.write(85 + SERVO_OFFSET);
        // delay(ROTATION_TIME);
        // servo.write(90);
        Serial.println(currentAngle);
        break;
        
      // Skręt w prawo
      case 'R':
        // currentAngle += angleStep;
        
        // // Zabezpieczenie przed przekroczeniem limitu MAX_TURN_ANGLE
        // if (currentAngle > (90 + MAX_TURN_ANGLE + SERVO_OFFSET)) {
        //   currentAngle = (90 + MAX_TURN_ANGLE) + SERVO_OFFSET;
        // }
        servo.write(95 + SERVO_OFFSET);
        // delay(ROTATION_TIME);
        // servo.write(90);
        Serial.println(currentAngle);
        break;

      // Wycentrowanie kierownicy
      case 'C':
        currentAngle = 90;
        servo.write(currentAngle);
        break;

      default:
        break;
    }
  }
}

// ==========================================
// FUNKCJE STERUJĄCE NAPĘDEM 
// (Na bazie pinu 7 i 8 z Twojego kodu)
// ==========================================

void driveForward() {
  Serial.println("--> MOTOR: PRZOD");
  // Ustawienie kierunku do przodu (zależnie od fizycznego podłączenia, u mnie: 7 LOW, 8 HIGH)
  digitalWrite(ROTATE_COUNTERCLOCKWISE, LOW);
  digitalWrite(ROTATE_CLOCKWISE, HIGH); 
  // Podanie predkosci (0-255)
  analogWrite(SPEED_CONTROL, speed);
}

void driveBackward() {
  Serial.println("<-- MOTOR: TYL");
  // Zmiana polaryzacji na przeciwną (7 HIGH, 8 LOW)
  digitalWrite(ROTATE_COUNTERCLOCKWISE, HIGH);
  digitalWrite(ROTATE_CLOCKWISE, LOW); 
  analogWrite(SPEED_CONTROL, speed);
}

void stopMotors() {
  Serial.println("-X- MOTOR: STOP");
  // Wyłączenie obu kierunków (hamulec) lub wyłączenie pinu PWM
  digitalWrite(ROTATE_COUNTERCLOCKWISE, LOW);
  digitalWrite(ROTATE_CLOCKWISE, LOW); 
  // analogWrite(SPEED_CONTROL, 0); // Opcjonalnie dodatkowe zgaszenie PWM
}