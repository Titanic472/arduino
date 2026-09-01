#include "SPI.h"
#include "Adafruit_GFX.h"
#include "Adafruit_ILI9341.h"
#include <DIYables_MultiFuncShield.h>

// display basic parameters
#define TFT_DC 9
#define TFT_CS 10
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC);

// visualization parameters
#define INIT_MESSAGE_FONT_SIZE 2
#define FONT_SIZE 4
#define BG_COLOR ILI9341_BLACK



// communication parameters
#define INIT 'i'
#define PING 'p'
#define INIT 'i'
#define ERR 'e'


void drawBackground() {
  tft.fillRect(0, 0, tft.width(), tft.height(), BG_COLOR);
  tft.drawRect(0, 0, tft.width(), tft.height(), ILI9341_MAGENTA);
}


void drawTextAtCenter(const char* text, bool fillBG = false, int yOffset = 0) {
  int16_t x1, y1;
  uint16_t textWidth, textHeight;
  tft.getTextBounds(text, 0, 0, &x1, &y1, &textWidth, &textHeight);

  tft.setCursor((tft.width() - textWidth) / 2, (tft.height() - textHeight) / 2 + yOffset);
  tft.println(text);
}


void setup() {
  MFS.begin();

  tft.begin();
  tft.setRotation(3);
  tft.setTextSize(INIT_MESSAGE_FONT_SIZE);

  // init wait text
  drawBackground();
  drawTextAtCenter("Waiting for initialization");

  // init
  Serial.begin(9600);
}


bool initialized = false;

void loop() {
  MFS.loop();
  if (Serial.available() > 0) {
    switch (Serial.read()) {
      case PING:
        Serial.println(PING);
        MFS.buzzer.beep(10);
        break;

      case INIT:
        drawInterface();
        initialized = true;
        break;

      case '\n':
      case '\r':
        break;

      default:
        Serial.println(ERR);
        MFS.buzzer.beep(10);
        delay(10);
        MFS.buzzer.stop();
        delay(150);
        MFS.buzzer.beep(10);
        delay(10);
        MFS.buzzer.stop();
        delay(150);
        MFS.buzzer.beep(10);

    }
  }


  if(!initialized):
    return;


  //redraw interface
}
