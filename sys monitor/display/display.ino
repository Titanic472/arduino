#include "SPI.h"
#include "Adafruit_GFX.h"
#include "Adafruit_ILI9341.h"

// display basic parameters
#define TFT_DC 9
#define TFT_CS 10
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC);

// visualization parameters
#define FONT_SIZE 2


// communication parameters
#define INIT 'i'
#define RECEIVED 'r' 


void drawTextAtCenter(const char* text, int yOffset = 0){
  // tft.height();
  int16_t x1, y1;
  uint16_t textWidth, textHeight;
  tft.getTextBounds(text, 0, 0, &x1, &y1, &textWidth, &textHeight);

  tft.setCursor((tft.width() - textWidth)/2, (tft.height() - textHeight)/2 + yOffset);
  tft.println(text);
}

void setup() {
  tft.begin();
  tft.setRotation(3);
  tft.setTextSize(FONT_SIZE);

  // init wait text
  tft.fillRect(0, 0, tft.width(), tft.height(), ILI9341_BLUE);
  tft.drawRect(0, 0, tft.width(), tft.height(), ILI9341_MAGENTA);
  drawTextAtCenter("Waiting for initialization");
  

  // TODO init
  Serial.begin(9600);
  while(Serial.available() == 0){
    Serial.println(INIT);
    delay(500);
  }
}

void loop() {
  // put your main code here, to run repeatedly:

}
