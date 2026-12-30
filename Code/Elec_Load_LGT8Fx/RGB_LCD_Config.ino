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
    if(I_Sett < 1000){
      tft.fillRect(75, 40, 15, 22, ST77XX_BLACK);
      tft.setCursor(93, 40);
      tft.print(I_Sett/100.0f, 2);
    }else{
      tft.setCursor(75, 40);
      tft.print(I_Sett/100.0f, 2);}
  }
  
  else if(CP == 1){
    tft.setTextSize(3);
    tft.setTextColor(0xFB36, ST77XX_BLACK);
    if(P_Sett < 100){
      tft.fillRect(75, 40, 34, 22, ST77XX_BLACK);
      tft.setCursor(113, 40);
      tft.print(P_Sett/10.0f, 1);
    }else if(P_Sett < 1000){
      tft.fillRect(75, 40, 20, 22, ST77XX_BLACK);
      tft.setCursor(95, 40);
      tft.print(P_Sett/10.0f, 1);}
    else{
      tft.setCursor(77, 40);
      tft.print(P_Sett/10.0f, 1);}
  }
  
  else if(CR == 1){
    tft.setTextSize(3);
    tft.setTextColor(0xFB36, ST77XX_BLACK);
    if(R_Sett < 10){
      tft.fillRect(86, 40, 59, 22, ST77XX_BLACK);
      tft.setCursor(148, 40);
      tft.print(R_Sett);
    }else if(R_Sett < 100){
      tft.fillRect(86, 40, 42, 22, ST77XX_BLACK);
      tft.setCursor(130, 40);
      tft.print(R_Sett);
    }else{
      tft.fillRect(86, 40, 24, 22, ST77XX_BLACK);
      tft.setCursor(112, 40);
      tft.print(R_Sett);
    }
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

void UnderLine(int DrawLine) {
  // Under Line Drawing
  tft.drawFastHLine(75, 65, 90, ST77XX_BLACK);
  switch (DrawLine) {
    case 0:
      tft.drawFastHLine(75, 65, 35, ST77XX_WHITE);
    break;
    case 1:
      tft.drawFastHLine(86, 65, 35, ST77XX_WHITE); //If CR mode
    break;
    case 2:
      tft.drawFastHLine(127, 65, 16, ST77XX_WHITE);
    break;
    case 3: 
      tft.drawFastHLine(110, 65, 16, ST77XX_WHITE); //If CP mode
    break;
    case 4: 
      tft.drawFastHLine(145, 65, 16, ST77XX_WHITE);
    break;
    default:
    break;
  }
}
