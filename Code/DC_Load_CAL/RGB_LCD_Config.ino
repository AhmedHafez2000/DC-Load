void display_data(){  
  
  // Voltage
  if(Volt < 10){
    tft.fillRect(180, 80, 25, 30, ST77XX_BLACK);
    tft.setCursor(85, 80);
    tft.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
    tft.setTextSize(4);
    tft.print(Volt,2);
  }
  else{
    tft.setCursor(85, 80);
    tft.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
    tft.setTextSize(4);
    tft.print(Volt,2);
  }

  
  // Current
  if(CIN < 1){
    tft.fillRect(157, 115, 25, 30, ST77XX_BLACK);
    tft.setCursor(85, 115);
    tft.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
    tft.setTextSize(4);
    tft.print(CIN*1000,0);
    if(CIN < 0.01){
      tft.setCursor(85, 115);
      tft.print("000");
    }
    tft.setTextSize(3);
    tft.setCursor(205, 120);
    tft.print("mA");
  }
  else if(CIN < 10 && CIN >= 1){
    //tft.fillRect(180, 80, 25, 30, ST77XX_BLACK);
    tft.setCursor(85, 115);
    tft.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
    tft.setTextSize(4);
    tft.print(CIN,2);
    tft.setTextSize(3);
    tft.setCursor(205, 120);
    tft.print(" A");
  }
  else{
    tft.setCursor(85, 115);
    tft.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
    tft.setTextSize(4);
    tft.print(CIN,2);
    tft.setTextSize(3);
    tft.setCursor(205, 120);
    tft.print(" A");
  }


  // SettingValue
  tft.setTextSize(3);
  tft.setTextColor(0xFB36, ST77XX_BLACK);
  if(SettingValue < 100){
    tft.fillRect(75, 40, 15, 22, ST77XX_BLACK);
    tft.setCursor(90, 40);
    tft.print(SettingValue);
  }else{
      tft.setCursor(75, 40);
      tft.print(SettingValue);}

  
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

// This function will be called once, when the button1 is pressed for a long time.
void longPressStart1() {
  if(DSG == 0 && Volt >= 1){
    delay(10);
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_GREEN,ST77XX_BLACK);
    tft.setCursor(170, 10);
    tft.print("ON ");
    DSG = 1;
    lastTime1 = millis();
    startTime1 = millis();
  }
  else{
    delay(10);
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_RED,ST77XX_BLACK);
    tft.setCursor(170, 10);
    tft.print("OFF");
    digitalWrite(OFF_Mode,HIGH);
    DSG = 0;
    mcp.setChannelValue(MCP4728_CHANNEL_A, 0, MCP4728_VREF_INTERNAL, MCP4728_GAIN_2X);
    lastTime1  = millis();
    startTime1 = millis();
  }
}  // longPressStart1
