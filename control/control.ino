#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>


RF24 radio(7, 8); // CE, CSN

const byte address[6] = "00001";

void setup() {
  Serial.begin(9600);
  radio.begin();
  if (!radio.isChipConnected()) {
    Serial.println("BLAD SPRZETOWY: Nie wykryto modulu nRF24!");
    while (1); // Zatrzymuje program
  }
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MIN);
  radio.stopListening();
  Serial.println("begin");
}

void loop() {
  char text[32] = "Hello World";
  bool result = radio.write(text, sizeof(text));
  if (result) {
    Serial.println("Wyslano");
  } else {
    Serial.println("Blad wysylania (brak potwierdzenia)");
  }
  delay(1000);
}