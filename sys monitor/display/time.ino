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