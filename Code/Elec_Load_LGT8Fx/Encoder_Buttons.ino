// =============== ENCODER HANDLING ====================
void rotaryISR() {

  rotary_state_t state = decoder.decode();
  if (state < CW) //No CCW or CW
    return;
  if (state == CCW) {
    Steps--;
  }
  else {
    Steps++;
  }
}

void handleEncoder() {
  int digit = Steps;
  Steps = 0;

  if (digit != 0) {
    changeDigit(digit);
  }
}

// ================= VALUE EDITING =====================

void changeDigit(int directions) {

  int multiplier;

  switch (selectedDigit) {
    case 0: multiplier = 100;  break; 
    case 1: multiplier = 10;   break; 
    case 2: multiplier = 1;    break; 
  }
  if (Sett) {
    if (CC) {
      I_Sett += directions * multiplier;

      if (I_Sett < 0) I_Sett = 0;
      if (I_Sett > MAX_Current) I_Sett = MAX_Current;
    }
    else if (CP) {
      P_Sett += directions * multiplier;

      if (P_Sett < 0) P_Sett = 0;
      if (P_Sett > MAX_Power) P_Sett = MAX_Power;
    }
    else if (CR) {
      R_Sett += directions * multiplier;

      if (R_Sett < 0) R_Sett = 0;
      if (R_Sett > MAX_Resistor) R_Sett = MAX_Resistor;
    }
  }
}
// ----- button 1 callback functions

// This function will be called when the button1 was pressed 1 time (and no 2. button press followed).
void click1() {
  if(CR == 1 && DSG == 0 && Sett == 0){
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_WHITE,ST77XX_BLACK);
    tft.setCursor(95, 10);
    tft.print("CC");
    tft.setTextColor(0x0638,ST77XX_BLACK);
    tft.setCursor(170, 40);
    tft.print("amp");
    CC = 1;
    CR = 0;
  }
  else if(CC == 1 && DSG == 0 && Sett == 0){
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_WHITE,ST77XX_BLACK);
    tft.setCursor(95, 10);
    tft.print("CP");
    tft.setTextColor(0x0638,ST77XX_BLACK);
    tft.setCursor(170, 40);
    tft.print("wat");
    CP = 1;
    CC = 0;
  }
  else if(CP == 1 && DSG == 0 && Sett == 0){
    tft.setTextSize(3);
    tft.setTextColor(ST77XX_WHITE,ST77XX_BLACK);
    tft.setCursor(95, 10);
    tft.print("CR");
    tft.setTextColor(0x0638,ST77XX_BLACK);
    tft.setCursor(170, 40);
    tft.print("ohm");
    CR = 1;
    CP = 0;
  }
  else if(Sett == 1){
    if (selectedDigit < 2){
      selectedDigit++;
      Digit();
    }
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
  if (selectedDigit > 0 && Sett == 1){
    selectedDigit--;
    Digit();
  }
}  // click2


void longPressStart2() {
  if(Sett == 0){
    Digit();
    Sett = 1;
  }
  else{
    UnderLine(9);
    Sett = 0;
  }
}  // longPressStart2


void Digit(){
  switch (selectedDigit){
    case 0:
      if(CR == 1){UnderLine(1);}
      else       {UnderLine(0);}
    break;
    case 1:
      if(CP == 1){UnderLine(3);}
      else       {UnderLine(2);}
    break;
    case 2:
      UnderLine(4);
    break;
  }
}
