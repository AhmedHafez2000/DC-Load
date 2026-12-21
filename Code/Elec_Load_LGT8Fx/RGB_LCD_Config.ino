void display_data(){  
  
  // Voltage
  tft.setCursor(85, 80);
  tft.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  tft.setTextSize(4);
  tft.print(Volt,2);
  if(Volt < 10){
    tft.fillRect(180, 80, 25, 30, ST77XX_BLACK);
  }

  
  // Current
  if(CIN < 1){
    tft.fillRect(157, 115, 45, 30, ST77XX_BLACK);
    tft.setCursor(85, 115);
    tft.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
    tft.setTextSize(4);
    tft.print(CIN*1000,0);
    if(CIN < 0.1){
      if(CIN < 0.01){
        tft.setCursor(85, 115);
        tft.print("000");
        }
      else{tft.fillRect(133, 115, 24, 30, ST77XX_BLACK);}
    }
    tft.setTextSize(3);
    tft.setCursor(205, 120);
    tft.print("mA");
  }
  else{
    tft.setCursor(85, 115);
    tft.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
    tft.setTextSize(4);
    tft.print(CIN,2);
    tft.setTextSize(3);
    tft.setCursor(205, 120);
    tft.print(" A");
    if(CIN < 10){
      tft.fillRect(180, 115, 23, 30, ST77XX_BLACK);
    }
  }


// Power
  if(Power < 10){
    tft.setCursor(85, 150);
    tft.setTextColor(ST77XX_MAGENTA, ST77XX_BLACK);
    tft.setTextSize(4);
    tft.print(Power,3);
  }
  else if(Power >= 10 && Power < 100){
    tft.setCursor(85, 150);
    tft.setTextColor(ST77XX_MAGENTA, ST77XX_BLACK);
    tft.setTextSize(4);
    tft.print(Power,2);
  }
  else{
    tft.setCursor(85, 150);
    tft.setTextColor(ST77XX_MAGENTA, ST77XX_BLACK);
    tft.setTextSize(4);
    tft.print(Power,1);
  }

  
  // Energy
  if(Energy < 100 && Energy > 10){
    tft.setTextSize(4);
    tft.setTextColor(0xFB36, ST77XX_BLACK);
    tft.setCursor(85, 185);
    tft.print(Energy,1);
  }
  else if(Energy < 10){
    tft.setTextSize(4);
    tft.setTextColor(0xFB36, ST77XX_BLACK);
    tft.setCursor(85, 185);
    tft.print(Energy,2);
  }
  else{
    tft.setTextSize(4);
    tft.setTextColor(0xFB36, ST77XX_BLACK);
    tft.setCursor(85, 185);
    tft.print(Energy,0);
  }


  // SettingValue
  if(CC == 1){
    tft.setTextSize(3);
    tft.setTextColor(0xFB36, ST77XX_BLACK);
    if(tho < 10){
      tft.fillRect(75, 40, 15, 22, ST77XX_BLACK);
      tft.setCursor(90, 40);
      tft.print(tho);
    }else{
      tft.setCursor(75, 40);
      tft.print(tho);}
    tft.setCursor(107, 40);
    tft.print(".");
    tft.setCursor(122, 40);
    tft.print(hun);
    tft.setCursor(140, 40);
    tft.print(dec);
  }
  else if(CP == 1){
      
    tft.setTextSize(3);
    tft.setTextColor(0xFB36, ST77XX_BLACK);
    if(tho < 10){
      tft.fillRect(75, 40, 15, 22, ST77XX_BLACK);
      tft.setCursor(90, 40);
      tft.print(tho);
    }else{
      tft.setCursor(75, 40);
      tft.print(tho);}
    tft.setCursor(110, 40);
    tft.print(hun);
    tft.setCursor(125, 40);
    tft.print(".");
    tft.setCursor(140, 40);
    tft.print(dec);
  }
  else if(CR == 1){
      
    tft.setTextSize(3);
    tft.setTextColor(0xFB36, ST77XX_BLACK);
    if(tho < 10){
      tft.fillRect(86, 40, 18, 22, ST77XX_BLACK);
      tft.setCursor(104, 40);
      tft.print(tho);
    }else{
      tft.setCursor(86, 40);
      tft.print(tho);}
    tft.setCursor(122, 40);
    tft.print(hun);
    tft.setCursor(140, 40);
    tft.print(dec);
  }

  // Temperature Printing
  tft.setTextSize(3);
  tft.setTextColor(0xDF00, ST77XX_BLACK);
  tft.setCursor(170, 219);
  tft.print(tempCelsius,0);


  // Time Printing
  tft.setTextSize(3);
  tft.setCursor(0, 219);
  tft.setTextColor(ST77XX_ORANGE,ST77XX_BLACK);
  tft.print("0");
  tft.print(hours);
  tft.print(":");
  if(minutes < 10){
    tft.print("0");
    tft.print(minutes);
  }else{tft.print(minutes);}
  tft.print(":");
  if(seconds < 10){
    tft.print("0");
    tft.print(seconds);
  }else{tft.print(seconds);}
}



// ----- button 1 callback functions

// This function will be called when the button1 was pressed 1 time (and no 2. button press followed).
void click1() {
  if(CR == 1 && DSG == 0){
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_WHITE,ST77XX_BLACK);
    tft.setCursor(95, 10);
    tft.print("CC");
    tft.setTextColor(0x0638,ST77XX_BLACK);
    tft.setCursor(170, 40);
    tft.print("amp");
    CC = 1;
    CR = 0;
    dec = 0;
    hun = 0;
    tho = 0;
    if(Sett == 1 && Tho == 1){  
      tft.drawFastHLine(75, 65, 85, ST77XX_BLACK);
      tft.drawFastHLine(75, 65, 35, ST77XX_WHITE);
    }
    Steps = 0;
  }
  else if(CC == 1 && DSG == 0){
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_WHITE,ST77XX_BLACK);
    tft.setCursor(95, 10);
    tft.print("CP");
    tft.setTextColor(0x0638,ST77XX_BLACK);
    tft.setCursor(170, 40);
    tft.print("wat");
    CP = 1;
    CC = 0;
    dec = 0;
    hun = 0;
    tho = 0;
    if(Sett == 1){
      tft.drawFastHLine(75, 65, 85, ST77XX_BLACK);
      if(Hun == 1){
        tft.drawFastHLine(110, 65, 16, ST77XX_WHITE);
      }else if(Tho == 1){
        tft.drawFastHLine(75, 65, 35, ST77XX_WHITE);
      }else{
        tft.drawFastHLine(140, 65, 16, ST77XX_WHITE);
      }
    }
    Steps = 0;
  }
  else if(CP == 1 && DSG == 0){
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_WHITE,ST77XX_BLACK);
    tft.setCursor(95, 10);
    tft.print("CR");
    tft.setTextColor(0x0638,ST77XX_BLACK);
    tft.setCursor(170, 40);
    tft.print("ohm");
    CR = 1;
    CP = 0;
    dec = 0;
    hun = 0;
    tho = 0;
    if(Sett == 1){
      tft.drawFastHLine(75, 65, 85, ST77XX_BLACK);
      if(Hun == 1){
        tft.drawFastHLine(122, 65, 16, ST77XX_WHITE);
      }else if(Tho == 1){
        tft.drawFastHLine(86, 65, 35, ST77XX_WHITE);
      }else{
        tft.drawFastHLine(140, 65, 16, ST77XX_WHITE);
      }
    }
    Steps = 0;
  }
}  // click1


// This function will be called when the button1 was pressed 2 times in a short timeframe.
void doubleclick1() {
  if(DSG == 1){
    if(Calc_energy == 1){Calc_energy = 0;}
    else if(Calc_energy == 0){
      Calc_energy = 1;
      Energy = 0;
      tft.fillRect(85, 185, 120, 30, ST77XX_BLACK);
    }
  }
}  // doubleclick1


// This function will be called once, when the button1 is pressed for a long time.
void longPressStart1() {
  if(DSG == 0 && Volt >= 1){
    delay(10);
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_GREEN,ST77XX_BLACK);
    tft.setCursor(170, 10);
    tft.print("ON ");
    DSG = 1;
    startTime = millis();
  }
  else{TurnOFF();}
}  // longPressStart1




// ... and the same for button 2:

void click2() {
  if(Sett == 1 && Hun == 1){
    Steps = 0;
    Tho = 1;
    Hun = 0;
    tft.drawFastHLine(75, 65, 85, ST77XX_BLACK);
    if(CR == 1){
      tft.drawFastHLine(86, 65, 35, ST77XX_WHITE);
    }
    else{
      tft.drawFastHLine(75, 65, 35, ST77XX_WHITE);
    }
  }
  else if(Sett == 1 && Tho == 1){
    Steps = 0;
    Dec = 1;
    Tho = 0;
    tft.drawFastHLine(75, 65, 80, ST77XX_BLACK);
    tft.drawFastHLine(140, 65, 16, ST77XX_WHITE);
  }
  else if(Sett == 1 && Dec == 1){
    Steps = 0;
    Hun = 1;
    Dec = 0;
    tft.drawFastHLine(75, 65, 85, ST77XX_BLACK);
    if(CP == 1){
      tft.drawFastHLine(110, 65, 16, ST77XX_WHITE);
    }
    else{
      tft.drawFastHLine(122, 65, 16, ST77XX_WHITE);
    }
  }
}  // click2


void longPressStart2() {
  if(Sett == 0){
    tft.drawFastHLine(140, 65, 16, ST77XX_WHITE);
    Sett = 1;
    Dec = 1;
  }
  else{
    tft.drawFastHLine(75, 65, 85, ST77XX_BLACK);
    Steps = 0;
    Sett = 0;
    Dec = 0;
    Hun = 0;
    Tho = 0;
  }
}  // longPressStart2
