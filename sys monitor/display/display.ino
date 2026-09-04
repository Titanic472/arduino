#include "SPI.h"
#include "Adafruit_GFX.h"
#include "Adafruit_ILI9341.h"
// #include <DIYables_MultiFuncShield.h>

// display basic parameters
#define TFT_DC 9
#define TFT_CS 10
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC);

// visualization parameters
#define INIT_MESSAGE_FONT_SIZE 2
#define FONT_SIZE 4
#define BG_COLOR ILI9341_BLACK
#define FONT_COLOR ILI9341_WHITE
#define BORDER_X_THICKNESS 2
#define BORDER_Y_THICKNESS 4
#define BORDER_COLOR ILI9341_MAGENTA

#define DATE_TEXT_POS 28, 8
#define TIME_TEXT_POS 28, 40
#define CPU_TEMP_TEXT_POS 28, 72
#define GPU_TEMP_TEXT_POS 28, 104
#define RAM_USAGE_TEXT_POS 28, 136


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


// INTERFACE
void drawBackground() {
  tft.fillRect(0, 0, tft.width(), tft.height(), BG_COLOR);
  int x = 0, y = 0;
  while(x < BORDER_X_THICKNESS || y < BORDER_Y_THICKNESS){
    tft.drawRect(x, y, tft.width() - x*2, tft.height() - y*2, BORDER_COLOR);
    if(x < BORDER_X_THICKNESS) x++;
    if(y < BORDER_Y_THICKNESS) y++;
  }
}


void drawTextAtCenter(const char* text, bool fillBG = false, int yOffset = 0) {
  int16_t x1, y1;
  uint16_t textWidth, textHeight;
  tft.getTextBounds(text, 0, 0, &x1, &y1, &textWidth, &textHeight);

  tft.setCursor((tft.width() - textWidth) / 2, (tft.height() - textHeight) / 2 + yOffset);
  tft.println(text);
}


void drawText(const char* text, int x, int y, bool fillBG = true){
  int16_t x1, y1;
  uint16_t textWidth, textHeight;
  tft.getTextBounds(text, 0, 0, &x1, &y1, &textWidth, &textHeight);

  tft.fillRect(x, y, textWidth, textWidth, BG_COLOR);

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
  // MFS.begin(); //used for debug irl

  tft.begin();
  tft.setRotation(3);
  tft.setTextSize(INIT_MESSAGE_FONT_SIZE);
  tft.setTextColor(FONT_COLOR, BG_COLOR);

  // init wait text
  drawBackground();
  drawTextAtCenter("Waiting for initialization");

  tft.setTextSize(FONT_SIZE);

  Serial.begin(9600);
  // for debug purpose
  Serial.setTimeout(10000);
  Serial.println("a");// wokwi trigger to show serial
}

// TIME
struct DateTime {
  uint16_t year;
  uint8_t month;   // 1-12
  uint8_t day;     // 1-31
  uint8_t hour;    // 0-23
  uint8_t minute;  // 0-59
  uint8_t second;  // 0-59
};

DateTime currentDT;
unsigned long millisAtSync = 0;

const uint8_t daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};


bool isLeapYear(uint16_t year) {
  return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}


void syncTime(){
  clearSerial();

  Serial.println(REQUEST_DATA);

  uint16_t year  = Serial.parseInt();
  
  // sync time after first data received
  millisAtSync = millis();

  uint8_t month  = Serial.parseInt();
  uint8_t day    = Serial.parseInt();
  uint8_t hour   = Serial.parseInt();
  uint8_t minute = Serial.parseInt();
  uint8_t second = Serial.parseInt();

  currentDT.year = year; 
  currentDT.month = month; 
  currentDT.day = day;
  currentDT.hour = hour; 
  currentDT.minute = minute; 
  currentDT.second = second;

  Serial.println(SUCCESS);
  clearSerial();
}


void updateTime() {
  unsigned long diff = millis() - millisAtSync;
  if(diff < 1000)
    return;
  
  // if something slows down the processor time will skip to correct value
  millisAtSync += diff - diff % 1000;
  currentDT.second += diff / 1000;
  
  if (currentDT.second >= 60) {
    currentDT.second -= 60;
    currentDT.minute++;
    if (currentDT.minute >= 60) {
      currentDT.minute -= 60;
      currentDT.hour++;
      if (currentDT.hour >= 24) {
        currentDT.hour -= 24;
        currentDT.day++;
        
        uint8_t dim = daysInMonth[currentDT.month - 1];
        if (currentDT.month == 2 && isLeapYear(currentDT.year)) dim = 29;
        
        if (currentDT.day > dim) {
          currentDT.day = 1;
          currentDT.month++;
          if (currentDT.month > 12) {
            currentDT.month = 1;
            currentDT.year++;
          }
        }
      }
    }
  }
}


void drawDate(){
  //TODO draw icon at init
  char buffer[11];
  snprintf(buffer, sizeof(buffer), "%02u.%02u.%04u", 
    (unsigned int)currentDT.day, 
    (unsigned int)currentDT.month, 
    (unsigned int)currentDT.year);

  drawText(buffer, DATE_TEXT_POS);
}


void drawTime(){
  //TODO draw icon at init
  char buffer[9];
  snprintf(buffer, sizeof(buffer), "%02u:%02u:%02u", 
    (unsigned int)currentDT.hour, 
    (unsigned int)currentDT.minute, 
    (unsigned int)currentDT.second);

  drawText(buffer, TIME_TEXT_POS);
}


void drawFloat(float number, int x, int y){
  //TODO draw icon at init, fix overlapping
  char buffer[6];
  snprintf(buffer, sizeof(buffer), "%.1f", number);

  drawText(buffer, x, y);
}


void drawInt(int number, int x, int y){
  //TODO draw icon at init, fix overlapping
  char buffer[4];
  snprintf(buffer, sizeof(buffer), "%d", number);

  drawText(buffer, x, y);
}



void drawInterface(){
  drawBackground();
  drawDate();
  drawTime();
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
  // MFS.loop();
  if (Serial.available() > 0) {
    switch (Serial.read()) {
      case PING:
        Serial.println(PING);
        // MFS.buzzer.beep(10);
        break;
      
      case INIT:
        drawInterface();
        initialized = true;
        Serial.println(SUCCESS);
        break;

      case SET_TIME:
        syncTime();
        break;

      case SET_CPU_TEMP:
        // TODO: display on screen as integer
        drawInt(getIntDataFromSerial(), CPU_TEMP_TEXT_POS);
        // MFS.display.print(getFloatDataFromSerial(), 1);
        break;

      case SET_GPU_TEMP:
        // TODO: display on screen as integer
        drawInt(getIntDataFromSerial(), GPU_TEMP_TEXT_POS);
        // MFS.display.print(getFloatDataFromSerial(), 1);
        break;

      case SET_RAM_USAGE:
        // TODO: display on screen
        drawFloat(getFloatDataFromSerial(), GPU_TEMP_TEXT_POS);
        // MFS.display.print(getFloatDataFromSerial(), 1);
        break;

      case '\n':
      case '\r':
        break;

      default:
        Serial.println(ERR);
        // MFS.buzzer.beep(10);
        // delay(10);
        // MFS.buzzer.stop();
        // delay(150);
        // MFS.buzzer.beep(10);
        // delay(10);
        // MFS.buzzer.stop();
        // delay(150);
        // MFS.buzzer.beep(10);

    }
  }

  updateTime();

  if(!initialized)
    return;
  
  drawTime();
  drawDate();
  //
  // MFS.display.print(currentDT.minute * 100 + currentDT.second, true);

  //redraw interface
}
