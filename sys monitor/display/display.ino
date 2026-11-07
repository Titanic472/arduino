#include "SPI.h"
#include "Adafruit_GFX.h"
#include "Adafruit_ILI9341.h"
// #include <DIYables_MultiFuncShield.h>

// display basic parameters
#define TFT_DC 9
#define TFT_CS 10
#define TFT_RST 11
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

// visualization parameters
#define INIT_MESSAGE_FONT_SIZE 2
#define FONT_SIZE 4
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
#define CPU_TEMP_TEXT_POS 40, 72
#define GPU_TEMP_TEXT_POS 40, 104
#define RAM_USAGE_TEXT_POS 40, 136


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

bool forceFullTimeRedraw = false;
bool secondUpdated = false;
bool minuteUpdated = false;
bool hourUpdated = false;
bool dateUpdated = false;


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

  tft.fillRect(x, y, textWidth, textHeight, BG_COLOR);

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

  tft.begin();
  tft.setRotation(1);
  tft.setTextSize(INIT_MESSAGE_FONT_SIZE);
  tft.setTextColor(FONT_COLOR, BG_COLOR);

  // init wait text
  drawBackground();
  drawTextAtCenter("Waiting for initialization");

  tft.setTextSize(FONT_SIZE);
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

  forceFullTimeRedraw = true; // force time redraw after sync
  dateUpdated = true; // force date redraw after sync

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
  secondUpdated = true;

  if (currentDT.second >= 60) {
    currentDT.second -= 60;
    currentDT.minute++;
    minuteUpdated = true;
    if (currentDT.minute >= 60) {
      currentDT.minute -= 60;
      currentDT.hour++;
      hourUpdated = true;
      if (currentDT.hour >= 24) {
        currentDT.hour -= 24;
        currentDT.day++;
        dateUpdated = true;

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


void drawDate(bool forceUpdate = false){
  if(!dateUpdated && !forceUpdate)
    return;

  dateUpdated = false;

  //TODO draw icon at init
  char buffer[11];
  snprintf(buffer, sizeof(buffer), "%02u.%02u.%04u",
    (unsigned int)currentDT.day,
    (unsigned int)currentDT.month,
    (unsigned int)currentDT.year);

  drawText(buffer, DATE_TEXT_POS);
}


void drawFullTime(){
  forceFullTimeRedraw = false;
  secondUpdated = false;
  minuteUpdated = false;
  hourUpdated = false;

  //TODO draw icon at init
  char buffer[9];
  snprintf(buffer, sizeof(buffer), "%02u:%02u:%02u",
    (unsigned int)currentDT.hour,
    (unsigned int)currentDT.minute,
    (unsigned int)currentDT.second);

  drawText(buffer, TIME_TEXT_POS);
}


// reduces screen flickering by only updating the changed parts of the time
void updateDrawnTime(){
  if(forceFullTimeRedraw){
    drawFullTime();
    return;
  }

  char buffer[3];
  if(secondUpdated){
    secondUpdated = false;
    snprintf(buffer, sizeof(buffer), "%02u", (unsigned int)currentDT.second);
    drawText(buffer, SECOND_TEXT_POS);
  }
  if(minuteUpdated){
    minuteUpdated = false;
    snprintf(buffer, sizeof(buffer), "%02u", (unsigned int)currentDT.minute);
    drawText(buffer, MINUTE_TEXT_POS);
  }
  if(hourUpdated){
    hourUpdated = false;
    snprintf(buffer, sizeof(buffer), "%02u", (unsigned int)currentDT.hour);
    drawText(buffer, HOUR_TEXT_POS);
  }
}


void drawFloat(float number, int x, int y){
  //TODO draw icon at init, fix overlapping
  char buffer[6];
  dtostrf(number, -1, 1, buffer);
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
        drawFloat(getFloatDataFromSerial(), RAM_USAGE_TEXT_POS);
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

  updateDrawnTime();
  drawDate();
  //
  // MFS.display.print(currentDT.minute * 100 + currentDT.second, true);

  //redraw interface
}


// ICONS (AI-GENERATED CODE AREA)

#include <avr/pgmspace.h>

#define ICON_SIZE   16
#define ICON_SCALE  2
#define ICON_X      4

// kolor RGB888 -> RGB565, działa jako stała w czasie kompilacji
#define RGB565(r, g, b) ((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3))

// KALENDARZ: 1 obrys, 2 nagłówek, 3 kółka, 4 dni, 5 dzisiejszy dzień
const char ICON_CALENDAR[16][17] PROGMEM = {
  "................",
  "....3......3....",
  "....3......3....",
  ".11111111111111.",
  ".12222222222221.",
  ".12222222222221.",
  ".1............1.",
  ".1.44..44..44.1.",
  ".1.44..44..44.1.",
  ".1............1.",
  ".1............1.",
  ".1.44..44..55.1.",
  ".1.44..44..55.1.",
  ".1............1.",
  ".11111111111111.",
  "................"
};
const uint16_t PAL_CALENDAR[] PROGMEM = {
  RGB565(230, 230, 240),
  RGB565(230, 60, 60),
  RGB565(150, 150, 165),
  RGB565(60, 170, 255),
  RGB565(255, 200, 0)
};

// ZEGAR: 1 obrys, 2 tarcza, 3 znaczniki i oś, 4 wskazówki
const char ICON_CLOCK[16][17] PROGMEM = {
  "................",
  ".....111111.....",
  "....11233211....",
  "...1222222221...",
  "..122224422221..",
  ".11222244222211.",
  ".12222244222221.",
  ".13222233444231.",
  ".13222233444231.",
  ".12222222222221.",
  ".11222222222211.",
  "..122222222221..",
  "...1222222221...",
  "....11233211....",
  ".....111111.....",
  "................"
};
const uint16_t PAL_CLOCK[] PROGMEM = {
  RGB565(0, 200, 230),
  RGB565(0, 40, 90),
  RGB565(255, 200, 0),
  RGB565(240, 240, 250)
};

// CPU: 1 nóżki, 2 obudowa, 3 wypełnienie, 4 rdzeń
const char ICON_CPU[16][17] PROGMEM = {
  "................",
  "....1.1..1.1....",
  "....1.1..1.1....",
  "...2222222222...",
  ".11233333333211.",
  "...2333333332...",
  ".11233444433211.",
  "...2334444332...",
  "...2334444332...",
  ".11233444433211.",
  "...2333333332...",
  ".11233333333211.",
  "...2222222222...",
  "....1.1..1.1....",
  "....1.1..1.1....",
  "................"
};
const uint16_t PAL_CPU[] PROGMEM = {
  RGB565(190, 190, 190),   // 1 nóżki
  RGB565(60, 170, 255),    // 2 obudowa
  RGB565(0, 40, 90),       // 3 wypełnienie
  RGB565(255, 150, 30)     // 4 rdzeń
};
// GPU: 1 obrys karty, 2 kość pamięci, 3 wentylator, 4 złoto (piasta i złącze), 5 blacha
const char ICON_GPU[16][17] PROGMEM = {
  "................",
  "................",
  "55..............",
  "5511111111111111",
  "551............1",
  "551..333...222.1",
  "551.3...3..222.1",
  "551.3.4.3..222.1",
  "551.3...3..222.1",
  "551..333...222.1",
  "551............1",
  "5511111111111111",
  "55..44444444....",
  "55..4.4.4.4.....",
  "................",
  "................"
};
const uint16_t PAL_GPU[] PROGMEM = {
  RGB565(0, 200, 90),
  RGB565(60, 170, 255),
  RGB565(200, 240, 255),
  RGB565(255, 200, 0),
  RGB565(190, 190, 190)
};

// RAM: 1 obrys modułu, 2 kości, 3 górny rząd kości, 4 złote styki
const char ICON_RAM[16][17] PROGMEM = {
  "................",
  "................",
  "................",
  "1111111111111111",
  "1..............1",
  "1.33.33..33.33.1",
  "1.22.22..22.22.1",
  "1.22.22..22.22.1",
  "1.22.22..22.22.1",
  "1..............1",
  "1111111111111111",
  ".4.4.4....4.4.4.",
  ".4.4.4....4.4.4.",
  "................",
  "................",
  "................"
};
const uint16_t PAL_RAM[] PROGMEM = {
  RGB565(0, 200, 90),
  RGB565(60, 170, 255),
  RGB565(200, 240, 255),
  RGB565(255, 200, 0)
};

// ciągłe serie pikseli tego samego koloru łączy w jeden fillRect
void drawIcon(const char icon[][17], const uint16_t* pal, int16_t x, int16_t y) {
  for (uint8_t row = 0; row < ICON_SIZE; row++) {
    uint8_t col = 0;
    while (col < ICON_SIZE) {
      char c = pgm_read_byte(&icon[row][col]);
      if (c == '.') { col++; continue; }
      uint8_t start = col;
      while (col < ICON_SIZE && pgm_read_byte(&icon[row][col]) == c) col++;
      tft.fillRect(x + start * ICON_SCALE, y + row * ICON_SCALE,
                   (col - start) * ICON_SCALE, ICON_SCALE,
                   pgm_read_word(&pal[c - '1']));
    }
  }
}

void drawIcons() {
  drawIcon(ICON_CALENDAR, PAL_CALENDAR, ICON_X, 8);
  drawIcon(ICON_CLOCK,    PAL_CLOCK,    ICON_X, 40);
  drawIcon(ICON_CPU,      PAL_CPU,      ICON_X, 72);
  drawIcon(ICON_GPU,      PAL_GPU,      ICON_X, 104);
  drawIcon(ICON_RAM,      PAL_RAM,      ICON_X, 136);
}
