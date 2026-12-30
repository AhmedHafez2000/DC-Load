// THIS FUNCTION WILL MAP THE float VALUES IN THE GIVEN RANGE
// This function was built using ChatGPT.

float linearizeVoltage(float x, float* xValues, float* yValues, int points) {
  // If x is out of bounds, clamp it to the min or max
  if (x <= xValues[0]) return yValues[0];
  if (x >= xValues[points - 1]) return yValues[points - 1];

  // Find the interval x is in
  for (int i = 0; i < points - 1; i++) {
    if (x >= xValues[i] && x <= xValues[i + 1]) {
      // Linear interpolation formula
      float x0 = xValues[i];
      float x1 = xValues[i + 1];
      float y0 = yValues[i];
      float y1 = yValues[i + 1];
      return y0 + (y1 - y0) * ((x - x0) / (x1 - x0));
    }
  }
  // Should never reach here
  return 0.0;
}


int Dac_PID(float CT){
  
  // Calculate PID terms
  error = (CT/3000) - (CIN/30);
  integral += error;
  derivative = error - previousError;
  previousError = error;

  // PID Output
  pidOutput = (kp * error) + (ki * integral) + (kd * derivative);

  // Limit PID output to DAC range (0 to 4095 for 12-bit DAC)
  int dacValue = constrain((int)(pidOutput*4095), 0, 4095);
  return dacValue;
}


//This functions will calculate the curret, voltage, power and energy values
void get_values(){
  
  float rawVIN       = 0;
  float rawVIN_True  = 0;
  float rawCIN       = 0; 
 
  // For loops is for averaging measured values we choose 50.
  // If needed this value can be increased to get more stable readings.
  
  for(int x = 0; x < 50; x++){
    rawVIN      += analogRead(Vin)  * (referenceVoltage / 4095.0); 
    rawVIN_True += analogRead(Vin_True)  * (referenceVoltage / 4095.0);   
    rawCIN      += analogRead(Cin)  * (referenceVoltage / 4095.0);
    //delay(1);
  }

  rawVIN    = rawVIN/50;
  rawVIN_True = rawVIN_True/50;
  rawCIN    = rawCIN/50;

  VIN = linearizeVoltage(rawVIN, VinVoltagePoints, correspondingVin, numPointsVin) ;
  VIN_True = linearizeVoltage(rawVIN_True, VinTrueVoltagePoints, correspondingVinTrue, numPointsVin_True) ;
  CIN = linearizeVoltage(rawCIN, CinVoltagePoints, correspondingCin, numPointsCin) ;


  //Voltage calibration:
  /*Serial.print("Voltage: ");         
  Serial.println(rawVIN,4);*/ 

  //True Voltage calibration:
  /*Serial.print("Voltage: ");         
  Serial.println(rawVIN_True,4);*/


/* Calibration Processs: 
     Voltage Readings:
         - We connect an accurate and stable voltage source to input terminals with an accurate voltmeter.
         - Uncomment Voltage calibration serial print code.
         - Set the voltage source for an example to 1V then open the terminal to see the MCU readings
           in my case Input Voltage = 0.087V, record these readings 
           in the VinVoltagePoints List with respect to corresponding voltages in correspondingVin list.
         - repeat this step with different voltages until reaching an accurate readings in LCD equal to 
           voltmeter in our available voltage range, in my case is 0-40V range.

      Current Readings:
      - There is a calipration code in this project used to calibrate Current in 0-20A range*/


  if(digitalRead(VinMode)){
    Volt = VIN_True;
  }else{Volt = VIN;}

  Power = Volt * CIN;
  
  if(Calc_energy == 1){
    //Serial.println(Energy);
    
    // Accumulate energy (Wh)
    // Power (W) × time (s) = Joules, divide by 3600 → Wh
    Energy += (Power * ((currentMillis - previousMillis)/1000.0))/3600.0;
  }
}


void FanControl(){
  
  // Convert the ADC value to voltage
  float voltage = (analogRead(temperature) / 4095.0) * 5.0;
  
  // Calculate the thermistor resistance
  float R_THERM = (R_FIXED * voltage) / (5.0 - voltage);

  // Calculate the temperature in Kelvin using the Steinhart-Hart equation
  float logR = log(R_THERM);
  float tempKelvin = 1.0 / (A + B * logR + C * logR * logR * logR);

  // Convert Kelvin to Celsius
  tempCelsius = tempKelvin - 273.15;

  // Fan control logic
  int fanSpeed;
    if (tempCelsius <= tempStart) {
      fanSpeed = 0; // Fan off below tempStart
    } 
    else if (tempCelsius >= tempMax) {
      fanSpeed = 255; // Full speed at or above tempMax
    } 
    else {
      // Smooth linear mapping between tempStart and tempMax
      fanSpeed = map(tempCelsius, tempStart, tempMax, 100, 255);
    }
    analogWrite(Fan, fanSpeed);
}

void Safety(){
  if(CIN > 17){
    TurnOFF();
    tft.setCursor(85, 115);
    tft.setTextColor(ST77XX_RED, ST77XX_BLACK);
    tft.setTextSize(4);
    tft.print(CIN,2);
    delay(2000);
  }
  else if(Power > 300){
    TurnOFF();
    tft.setCursor(85, 150);
    tft.setTextColor(ST77XX_RED, ST77XX_BLACK);
    tft.setTextSize(4);
    tft.print(Power,1);
    delay(2000);
  }
}


void mode_calc(){
  
  float controlTarget = 0;
  if(CC == 1 && DSG == 1){
    if(Volt >= 1 && I_Sett > 0){
      
      unsigned long currentMillis1 = millis();
      digitalWrite(OFF_Mode,LOW);
      controlTarget = I_Sett;
      // Directly use desired current
      int dacValue = Dac_PID(controlTarget);

      // Update MCP4728 DAC
      mcp.setChannelValue(MCP4728_CHANNEL_A, dacValue, MCP4728_VREF_INTERNAL, MCP4728_GAIN_2X);      

      // Calculate the elapsed time
      unsigned long elapsedSeconds = (currentMillis1 - startTime) / 1000.0; // Time in seconds
      hours = elapsedSeconds / 3600;
      minutes = (elapsedSeconds % 3600) / 60;
      seconds = elapsedSeconds % 60;
    }
    else{TurnOFF();}
  }
  if(CP == 1 && DSG == 1){
    if(Volt >= 1 && P_Sett > 0){
    
      unsigned long currentMillis1 = millis();
      digitalWrite(OFF_Mode,LOW);
      
      // I = P / V
      controlTarget = P_Sett / (Volt*10); 
      int dacValue = Dac_PID(controlTarget*100);
      
      // Update MCP4728 DAC
      mcp.setChannelValue(MCP4728_CHANNEL_A, dacValue, MCP4728_VREF_INTERNAL, MCP4728_GAIN_2X);      

      // Calculate the elapsed time
      unsigned long elapsedSeconds = (currentMillis1 - startTime) / 1000.0; // Time in seconds
      hours = elapsedSeconds / 3600;
      minutes = (elapsedSeconds % 3600) / 60;
      seconds = elapsedSeconds % 60;
    }
    else{TurnOFF();}
  }
  if(CR == 1 && DSG == 1){
    if(Volt >= 1 && R_Sett > 0){
    
      unsigned long currentMillis1 = millis();
      digitalWrite(OFF_Mode,LOW);
      
      // I = V / R
      controlTarget = Volt / (R_Sett); 
      int dacValue = Dac_PID(controlTarget*100);
      
      // Update MCP4728 DAC
      mcp.setChannelValue(MCP4728_CHANNEL_A, dacValue, MCP4728_VREF_INTERNAL, MCP4728_GAIN_2X);      

      // Calculate the elapsed time
      unsigned long elapsedSeconds = (currentMillis1 - startTime) / 1000.0; // Time in seconds
      hours = elapsedSeconds / 3600;
      minutes = (elapsedSeconds % 3600) / 60;
      seconds = elapsedSeconds % 60;
    }
    else{TurnOFF();}
  }
}

void TurnOFF(){
      digitalWrite(OFF_Mode,HIGH);
      mcp.setChannelValue(MCP4728_CHANNEL_A, 0, MCP4728_VREF_INTERNAL, MCP4728_GAIN_2X);
      tft.setTextSize(3);
      tft.setTextColor(ST77XX_RED, ST77XX_BLACK);
      tft.setCursor(170, 10);
      tft.print("OFF");
      DSG = 0;
      integral = 0;
      derivative = 0;
      Calc_energy = 0;
      delay(10);
}
