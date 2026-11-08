#include "SPI.h"
#include "Adafruit_GFX.h"
#include "Adafruit_ILI9341.h"
#include <Wire.h>
#include <Adafruit_AHTX0.h>

// function sketches
void drawIcons();
void drawDate(bool forceUpdate = false);
void drawFullTime();
void updateDrawnTime();
void syncTime();


// display basic parameters
#define TFT_DC 9
#define TFT_CS 10
#define TFT_RST 11
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

Adafruit_AHTX0 aht;

// visualization parameters
#define INIT_MESSAGE_FONT_SIZE 2
#define FONT_SIZE 4
#define TEMPERATURE_FONT_SIZE 2
#define BG_COLOR ILI9341_BLACK
#define FONT_COLOR ILI9341_WHITE
#define BORDER_X_THICKNESS 2
#define BORDER_Y_THICKNESS 4
#define BORDER_COLOR ILI9341_MAGENTA

// position is global, todo make it relative to the screen size (multiply by font size later)
#define DATE_TEXT_POS 40, 8
#define TIME_TEXT_POS 40, 40
#define SECOND_TEXT_POS 4 + 36 + 24 * 6, 40
#define MINUTE_TEXT_POS 4 + 36 + 24 * 3, 40
#define HOUR_TEXT_POS 4 + 36, 40

#define DATE_ICON_POS 4, 8
#define TIME_ICON_POS 4, 40


#define CPU_TEMP_TEXT_POS 40, 72
#define GPU_TEMP_TEXT_POS 40, 104
#define RAM_USAGE_TEXT_POS 40, 136

#define CPU_TEMP_ICON_POS 4, 72
#define GPU_TEMP_ICON_POS 4, 104
#define RAM_USAGE_ICON_POS 4, 136


#define AMBIENT_TEMP_TEXT_POS 100, 216
#define HUMIDITY_TEXT_POS     186, 216

#define AMBIENT_TEMP_ICON_POS 84, 216
#define HUMIDITY_ICON_POS     170, 216


// communication parameters
#define INIT 'i'
#define PING 'p'
#define SET_TIME 't'
#define REQUEST_DATA 'r'
#define SUCCESS 's'
#define SET_CPU_TEMP 'C'
#define SET_GPU_TEMP 'G'
#define SET_RAM_USAGE 'R'
#define ERR 'e'
#define ERR_ALREADY_INITIALIZED "e1"

bool forceFullTimeRedraw = false;
bool secondUpdated = false;
bool minuteUpdated = false;
bool hourUpdated = false;
bool dateUpdated = false;

sensors_event_t humidity, temp;

// INTERFACE
void drawBackground() {
  tft.fillScreen(BG_COLOR);
  int x = 0, y = 0;
  while(x < BORDER_X_THICKNESS || y < BORDER_Y_THICKNESS){
    tft.drawRect(x, y, tft.width() - x*2, tft.height() - y*2, BORDER_COLOR);
    if(x < BORDER_X_THICKNESS) x++;
    if(y < BORDER_Y_THICKNESS) y++;
  }
}


void drawTextAtCenter(const char* text, int yOffset = 0) {
  int16_t x1, y1;
  uint16_t textWidth, textHeight;
  tft.getTextBounds(text, 0, 0, &x1, &y1, &textWidth, &textHeight);

  tft.setCursor((tft.width() - textWidth) / 2, (tft.height() - textHeight) / 2 + yOffset);
  tft.println(text);
}


// draw full text at screen
void drawText(const char* text, int16_t x, int16_t y){
  int16_t x1, y1;
  uint16_t textWidth, textHeight;

  tft.setCursor(x, y);
  tft.println(text);
}


// TOOLS
void clearSerial(){
  while(Serial.available() > 0){
    Serial.read();
  }
}


void setup() {
  Serial.begin(38400);
  while (!Serial);
  // for debug purpose
  Serial.setTimeout(10000);

  // start temperature sensor
  aht.begin();
  // default values
  temp.temperature = 0.0;
  humidity.relative_humidity = 0.0;

  // start LCD
  tft.begin();
  tft.setRotation(1);
  tft.setTextSize(INIT_MESSAGE_FONT_SIZE);
  tft.setTextColor(FONT_COLOR, BG_COLOR);

  // init wait text
  drawBackground();
  drawTextAtCenter("Waiting for initialization");

  tft.setTextSize(FONT_SIZE);
}


void drawFloat(float number, int x, int y, char postfix = ' '){
  //TODO draw icon at init, fix overlapping
  char buffer[6];
  dtostrf(number, 5, 1, buffer);
  buffer[5] = postfix;
  buffer[6] = '\0';
  drawText(buffer, x, y);
}


void drawInt(int number, int x, int y, char postfix = ' '){
  //TODO draw icon at init, fix overlapping
  char buffer[5];
  snprintf(buffer, sizeof(buffer), "%3d%c", number, postfix);

  drawText(buffer, x, y);
}


void drawTempAndHumidity(){
  tft.setTextSize(TEMPERATURE_FONT_SIZE);

  drawFloat(temp.temperature, AMBIENT_TEMP_TEXT_POS);

  drawInt(humidity.relative_humidity, HUMIDITY_TEXT_POS, '%');

  tft.setTextSize(FONT_SIZE);
}


void drawInterface(){
  drawBackground();
  drawIcons();
  drawDate();
  drawFullTime();
}


// other data
float getFloatDataFromSerial(){
  clearSerial();

  Serial.println(REQUEST_DATA);

  float receivedData = Serial.parseFloat();

  Serial.println(SUCCESS);
  clearSerial();
  // MFS.display.print(data);
  return receivedData;
}


int getIntDataFromSerial(){
  clearSerial();

  Serial.println(REQUEST_DATA);

  int receivedData = Serial.parseInt();

  Serial.println(SUCCESS);
  clearSerial();
  // MFS.display.print(data);
  return receivedData;
}


bool initialized = false;

void loop() {
  if (Serial.available() > 0) {
    switch (Serial.read()) {
      case PING:
        Serial.println(PING);
        // MFS.buzzer.beep(10);
        break;

      case INIT:
        if(initialized){
          Serial.println(ERR_ALREADY_INITIALIZED);
          break;
        }

        drawInterface();
        initialized = true;
        Serial.println(SUCCESS);
        break;

      case SET_TIME:
        syncTime();
        break;

      case SET_CPU_TEMP:
        drawInt(getIntDataFromSerial(), CPU_TEMP_TEXT_POS);
        break;

      case SET_GPU_TEMP:
        drawInt(getIntDataFromSerial(), GPU_TEMP_TEXT_POS);
        break;

      case SET_RAM_USAGE:
        drawFloat(getFloatDataFromSerial(), RAM_USAGE_TEXT_POS, '%');
        break;

      case '\n':
      case '\r':
        break;

      default:
        Serial.println(ERR);
    }
  }

  updateTime();

  if(!initialized)
    return;

  // update interface
  updateDrawnTime();
  drawDate();

  aht.getEvent(&humidity, &temp);
  drawTempAndHumidity();

}
