#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(6, 7); // CE, CSN

const byte address[6] = "00001";

void setup() {
  Serial.begin(9600);
  radio.begin();
  if (!radio.isChipConnected()) {
    Serial.println("BLAD SPRZETOWY: Nie wykryto modulu nRF24!");
    while(1);
  }
  radio.openReadingPipe(1, address);
  radio.setPALevel(RF24_PA_MIN);
  radio.startListening();
  Serial.println("begin");
}

void loop() {
  if (radio.available()) {
    char text[32] = {0};
    radio.read(text, sizeof(text));
    if(text[0] != 0)
      Serial.println(text);
  }
}