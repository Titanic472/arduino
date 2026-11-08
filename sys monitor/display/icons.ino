// ICONS (AI-GENERATED CODE AREA)

#include <avr/pgmspace.h>

#define ICON_SIZE   16
#define ICON_SCALE  2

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


// TERMOMETR: 1 obrys, 2 rtęć, 3 odblask, 4 podziałka
const char ICON_THERMO[16][17] PROGMEM = {
  "................",
  "......11........",
  ".....1..1.44....",
  ".....1..1.......",
  ".....1..1.4.....",
  ".....1221.......",
  ".....1221.44....",
  ".....1221.......",
  ".....1221.......",
  "....122221......",
  "...13222221.....",
  "...12222221.....",
  "...12222221.....",
  "....122221......",
  ".....1111.......",
  "................"
};
const uint16_t PAL_THERMO[] PROGMEM = {
  RGB565(230, 230, 240),
  RGB565(230, 60, 60),
  RGB565(255, 190, 190),
  RGB565(150, 150, 165)
};

// KROPLA: 1 obrys, 2 wypełnienie, 3 odblask
const char ICON_DROP[16][17] PROGMEM = {
  "................",
  ".......11.......",
  ".......11.......",
  "......1221......",
  "......1221......",
  ".....122221.....",
  ".....122221.....",
  "....12222221....",
  "....12222221....",
  "...1232222221...",
  "...1232222221...",
  "...1232222221...",
  "....12222221....",
  ".....122221.....",
  "......1111......",
  "................"
};
const uint16_t PAL_DROP[] PROGMEM = {
  RGB565(90, 185, 255),
  RGB565(20, 110, 220),
  RGB565(220, 240, 255)
};

// ciągłe serie pikseli tego samego koloru łączy w jeden fillRect
void drawIcon(const char icon[][17], const uint16_t* pal, int16_t x, int16_t y, uint8_t scale = ICON_SCALE) {
  for (uint8_t row = 0; row < ICON_SIZE; row++) {
    uint8_t col = 0;
    while (col < ICON_SIZE) {
      char c = pgm_read_byte(&icon[row][col]);
      if (c == '.') { col++; continue; }
      uint8_t start = col;
      while (col < ICON_SIZE && pgm_read_byte(&icon[row][col]) == c) col++;
      tft.fillRect(x + start * scale, y + row * scale,
                   (col - start) * scale, scale,
                   pgm_read_word(&pal[c - '1']));
    }
  }
}

void drawIcons() {
  drawIcon(ICON_CALENDAR, PAL_CALENDAR, DATE_ICON_POS);
  drawIcon(ICON_CLOCK,    PAL_CLOCK,    TIME_ICON_POS);
  drawIcon(ICON_CPU,      PAL_CPU,      CPU_TEMP_ICON_POS);
  drawIcon(ICON_GPU,      PAL_GPU,      GPU_TEMP_ICON_POS);
  drawIcon(ICON_RAM,      PAL_RAM,      RAM_USAGE_ICON_POS);
  drawIcon(ICON_THERMO,   PAL_THERMO,   AMBIENT_TEMP_ICON_POS, 1);
  drawIcon(ICON_DROP,     PAL_DROP,     HUMIDITY_ICON_POS, 1);
}