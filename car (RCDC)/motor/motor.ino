#include <SoftwareSerial.h>

// --- KONFIGURACJA BLUETOOTH ---
SoftwareSerial btSerial(2, 3); // RX: D2, TX: D3

// --- KONFIGURACJA SILNIKÓW ---
// UWAGA: Potrzebujesz teraz podpiąć obie strony sterownika L298N (Iduino)!
// Lewy silnik (np. IN1, IN2, ENA) i prawy silnik (np. IN3, IN4, ENB).

// LEWY SILNIK (Napęd A)
const int ENA_LEFT = 5;       // Predkosc
const int IN1_LEFT = 7;       // Kierunek
const int IN2_LEFT = 8;       // Kierunek

// PRAWY SILNIK (Napęd B)
const int ENB_RIGHT = 6;      // Predkosc
const int IN3_RIGHT = 9;      // Kierunek
const int IN4_RIGHT = 10;     // Kierunek

// --- PARAMETRY JAZDY ---
int speed = 255;                      // Predkosc główna (0 - 255)
const int TURN_TIME = 200;            // Czas trwania skrętu (w milisekundach) po otrzymaniu L/R

// Zmienna trzymajca aktywny kierunek calej maszyny ('F', 'B' lub 'S')
char currentDirection = 'S'; 

void setup() {
  Serial.begin(9600);
  btSerial.begin(9600);
  
  // Konfiguracja pinow - LEWA STRONA
  pinMode(ENA_LEFT, OUTPUT); 
  pinMode(IN1_LEFT, OUTPUT); 
  pinMode(IN2_LEFT, OUTPUT);
  
  // Konfiguracja pinow - PRAWA STRONA
  pinMode(ENB_RIGHT, OUTPUT); 
  pinMode(IN3_RIGHT, OUTPUT); 
  pinMode(IN4_RIGHT, OUTPUT);

  // Na starcie silniki wyłączone
  stopMotors(); 
  
  Serial.println("Tryb Czolgu aktywowany. Oczekuje komend Bluetooth...");
}

void loop() {
  if (btSerial.available()) {
    char data = btSerial.read();
    Serial.print("Odebrano: ");
    Serial.println(data);
    
    switch (data) {
      
      // KOMENDY GŁÓWNE
      case 'F':
        currentDirection = 'F';
        driveForward();
        break;
        
      case 'B':
        currentDirection = 'B';
        driveBackward();
        break;
        
      case 'S':// Uznajmy C za powrot do stopu, bo serwo zniknęło
        currentDirection = 'S';
        stopMotors();
        break;
        
      // MANEWRY SKRĘCANIA
      case 'L':
        turnLeft();
        break;
        
      case 'R':
        turnRight();
        break;

      default:
        break;
    }
  }
}

// ==========================================
// FUNKCJE STERUJĄCE
// ==========================================

void driveForward() {
  // Lewa strona do przodu
  digitalWrite(IN1_LEFT, LOW);
  digitalWrite(IN2_LEFT, HIGH); 
  analogWrite(ENA_LEFT, speed);
  
  // Prawa strona do przodu
  digitalWrite(IN3_RIGHT, LOW);
  digitalWrite(IN4_RIGHT, HIGH); 
  analogWrite(ENB_RIGHT, speed);
}

void driveBackward() {
  // Lewa strona do tyłu
  digitalWrite(IN1_LEFT, HIGH);
  digitalWrite(IN2_LEFT, LOW); 
  analogWrite(ENA_LEFT, speed);
  
  // Prawa strona do tyłu
  digitalWrite(IN3_RIGHT, HIGH);
  digitalWrite(IN4_RIGHT, LOW); 
  analogWrite(ENB_RIGHT, speed);
}

void stopMotors() {
  // Wyłącz oba
  digitalWrite(IN1_LEFT, LOW);
  digitalWrite(IN2_LEFT, LOW); 
  analogWrite(ENA_LEFT, 0);

  digitalWrite(IN3_RIGHT, LOW);
  digitalWrite(IN4_RIGHT, LOW); 
  analogWrite(ENB_RIGHT, 0);
}

// --- LOGIKA SKRĘTU CHWILOWEGO ---
// Kręcenie gąsienic/kół w przeciwnych kierunkach na ustalony TURN_TIME

void turnLeft() {
  Serial.println("Skret W LEWO");
  
  // Lewe wstecz
  digitalWrite(IN1_LEFT, HIGH);
  digitalWrite(IN2_LEFT, LOW); 
  analogWrite(ENA_LEFT, speed);
  
  // Prawe naprzod
  digitalWrite(IN3_RIGHT, LOW);
  digitalWrite(IN4_RIGHT, HIGH); 
  analogWrite(ENB_RIGHT, speed);
  
  // Trzymaj stan przez chwile
  delay(TURN_TIME);
  
  // Przywroc pierwotny ruch (przód, tył lub stoj w miejscu)
  restoreState();
}

void turnRight() {
  Serial.println("Skret W PRAWO");
  
  // Lewe naprzod
  digitalWrite(IN1_LEFT, LOW);
  digitalWrite(IN2_LEFT, HIGH); 
  analogWrite(ENA_LEFT, speed);
  
  // Prawe wstecz
  digitalWrite(IN3_RIGHT, HIGH);
  digitalWrite(IN4_RIGHT, LOW); 
  analogWrite(ENB_RIGHT, speed);

  // Trzymaj stan przez chwile
  delay(TURN_TIME);
  
  // Przywroc pierwotny ruch (przód, tył lub stoj w miejscu)
  restoreState();
}

// Przywraca stan jazdy sprzed wciśnięcia skrętu
void restoreState() {
  if (currentDirection == 'F') {
    driveForward();
  } 
  else if (currentDirection == 'B') {
    driveBackward();
  } 
  else {
    stopMotors();
  }
}