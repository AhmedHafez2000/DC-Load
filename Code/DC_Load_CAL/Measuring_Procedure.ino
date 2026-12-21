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

// ---------------------------------------------------------------------------
// rotaryISR()
// Interrupt routine for the rotary encoder. Each detent changes "Steps" by 1.
// Steps is the user's setting: 0..200.
//   - In calibration mode it sets the DAC level directly (Steps * 20).
// ---------------------------------------------------------------------------
void rotaryISR()
{
    rotary_state_t state = decoder.decode();
    if (state < CW) //No CCW or CW
        return;
    if (state == CCW){Steps--;}    
    else{Steps++;}
    Steps = constrain((Steps),0,200);          // keep within 0..200
}


// ---------------------------------------------------------------------------
// Measures the input voltage and current:
//   1) Reads each ADC channel 50 times and averages.
//   2) Converts the ADC count (0..4095, 12-bit) to volts at the pin.
//   3) Passes that raw voltage through linearizeVoltage() to get the real
//      voltage (VIN) and real current (CIN) using the calibration tables.
// ---------------------------------------------------------------------------
void get_values()
{
  float rawVIN       = 0;
  float rawVIN_True  = 0;
  float rawCIN       = 0; 
 
  // For loops is for averaging measured values we choose 50.
  // If needed this value can be increased to get more stable readings.
  
  for(int x = 0; x < 50; x++){
    rawVIN      += analogRead(Vin)  * (referenceVoltage / 4095.0); 
    rawVIN_True += analogRead(Vin_True)  * (referenceVoltage / 4095.0); 
    rawCIN      += analogRead(Cin)  * (referenceVoltage / 4095.0);
    delay(1);
  }

  rawVIN    = rawVIN/50;
  rawVIN_True = rawVIN_True/50;
  rawCIN    = rawCIN/50;

  VIN = linearizeVoltage(rawVIN, VinVoltagePoints, correspondingVin, numPointsVin) ;
  VIN_True = linearizeVoltage(rawVIN_True, VinTrueVoltagePoints, correspondingVinTrue, numPointsVin_True) ;
  CIN = linearizeVoltage(rawCIN, CinVoltagePoints, correspondingCin, numPointsCin) ;


  // ------------------------------------------------------------------
  // CALIBRATION PRINTS (uncomment ONE at a time while calibrating)
  //
  // Prints the RAW averaged voltage at the voltage-sense ADC pin, in volts,
  // with 4 decimals. This is NOT the real input voltage, it is what the MCU
  // sees BEFORE linearizeVoltage(). Example output (one line per call):
  //     Voltage: 0.087
  // -> with the source set to 1 V, the MCU pin reads 0.087 V.
  // Record the pair (0.087 , 1.000) in VinVoltagePoints / correspondingVin.
  /*Serial.print("Voltage: ");
  Serial.println(rawVIN,4);*/
  
  /*Serial.print("Voltage True: ");
  Serial.println(rawVIN_True,4);*/

  // Same idea for the current-sense ADC pin. Example output:
  //     Current: 0.1374
  // -> with a 1.007 A load, the MCU pin reads 0.1374 V (volts, not amps!).
  // Record the pair (0.1374 , 1.007) in CinVoltagePoints / correspondingCin.
  /*Serial.print("Current: ");
  Serial.println(rawCIN,4);/*


/* Calibration Process:
     Voltage Readings:
         - Connect input and output voltage terminals together to use one source for calibration.
         - Then connect an accurate and stable voltage source to them, with an accurate voltmeter.
         - Uncomment the Voltage calibration serial print code.
         - Set the voltage source, for example, to 1V, then open the serial terminal to see the MCU readings.
           In my case Input Voltage = 0.087V. Record these readings
           in the VinVoltagePoints with the corresponding voltages in the correspondingVIN list.
         - Repeat with different voltages until the LCD reading equals the voltmeter
           over the available voltage range (in my case 0-40V).

      Current Readings:
         - Connect the input to a bench power supply to the input terminals with an accurate ammeter.
         - Uncomment the Current calibration serial print code.
         - Set the current with the rotary encoder, for example, to 1A (on display is 1000), and hold press start button to activate load.
         - Open the serial terminal to see the MCU readings.
         - In my case Input Voltage = 0.1374V, Record these readings
           in the CinVoltagePoints list with the corresponding currents in the correspondingCin list.
         - Don't forget to calibrate the zero-ampere point first.
         - Repeat with all possible ranges until the LCD reading equals the ammeter
           over the available current range (in my case 0-17A).*/


  Volt = VIN;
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
  if (tempCelsius >= tempStart) {
    if (tempCelsius >= tempMax) {
      analogWrite(Fan, 255);
    } else {
      // Scale fan speed linearly between tempStart and tempMax
      analogWrite(Fan, map(tempCelsius, tempStart, tempMax, 100, 255));
    }
  }else if(tempCelsius < tempStart){
    analogWrite(Fan, 0);
  }
}


void mode_calc(){
  
  SettingValue = constrain((Steps*100),0,20000);
  
  float controlTarget = 0;
  if(DSG == 1){
    if(Volt >= 1 && SettingValue > 0){
      // Calculate the elapsed time in seconds
      unsigned long currentMillis1 = millis();
      float elapsedTime = (currentMillis1 - lastTime1) / 1000.0;  // Time in seconds
      lastTime1 = currentMillis1;
      digitalWrite(OFF_Mode,LOW);
      
      // CALIBRATION / OPEN-LOOP DAC VALUE:
      // Each encoder step = 20 DAC counts. The MCP4728 uses its internal
      // 2.048 V reference with 2x gain -> 4.096 V full scale over 4096 counts
      // = 1 mV per count. So each step raises the DAC voltage by 20 mV:
      //     Steps = 0   -> 0 mV
      //     Steps = 50  -> 1000 mV (1.0 V)
      //     Steps = 200 -> 4000 mV (4.0 V, max)
      int Setting = Steps*20;
      // Update MCP4728 DAC
      mcp.setChannelValue(MCP4728_CHANNEL_A, Setting, MCP4728_VREF_INTERNAL, MCP4728_GAIN_2X);      
          
      unsigned long elapsedSeconds = (currentMillis1 - startTime1) / 1000.0; // Time in seconds
      hours = elapsedSeconds / 3600;
      minutes = (elapsedSeconds % 3600) / 60;
      seconds = elapsedSeconds % 60;
    }
    else{
      digitalWrite(OFF_Mode,HIGH);
      mcp.setChannelValue(MCP4728_CHANNEL_A, 0, MCP4728_VREF_INTERNAL, MCP4728_GAIN_2X);
      tft.setTextSize(3);
      tft.setTextColor(ST77XX_RED, ST77XX_BLACK);
      tft.setCursor(170, 10);
      tft.print("OFF");
      error = 0;
      integral = 0;
      derivative = 0;
      DSG = 0;
      delay(10);
    }
  }
}
