// Code Created by Make 2 Fix (Eng.Ahmed Hafez)
// 13/12/2024
// Finished 25/10/2025
// Modified 29/12/2026
// Version 1.1

#include <avr/io.h>
#include <avr/interrupt.h>
#include <Adafruit_MCP4728.h>
#include <Adafruit_GFX.h>           // Core graphics library
#include <Adafruit_ST7789.h>        // Hardware-specific library for ST7789
#include <SPI.h>                    // Arduino SPI library
#include <Wire.h>
#include <OneButton.h>
#include <NRotary.h>

// ST7789 TFT module connections
#define TFT_CS   10  // define chip select pin
#define TFT_DC   9   // define data/command pin
#define TFT_RST  8   // define reset pin, or set to -1 and connect to Arduino RESET pin
//  SDA to pin 11
//  SCL to pin 13

#define Mode_Start   4   // define button to select mode or start and stop
#define Digit_change 6   // define button to select digit to change 
#define OFF_Mode     12  // force to turn off
#define Fan          5
#define VinMode      7
#define ROTARY_A_PIN 2
#define ROTARY_B_PIN 3


// Analog Pin Config
#define Vin         15
#define Vin_True    16
#define Cin         14
#define temperature 17

// Initialize Adafruit ST7789 TFT library

// OPTION 1 (recommended) is to use the HARDWARE SPI pins, which are unique
// to each board and not reassignable. For Arduino Uno: MOSI = pin 11 and
// SCLK = pin 13. This is the fastest mode of operation.

// To use this mode we have to modify Adafruit-GFX-Library as shown in the
// following link:
// https://github.com/adafruit/Adafruit-GFX-Library/pull/313

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);


// OPTION 2 lets you interface the display using ANY TWO or THREE PINS,
// tradeoff being that performance is not as fast as hardware SPI above.
#define TFT_MOSI 11  // Data out
#define TFT_CLK 13  // Clock out

//Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_MOSI, TFT_CLK,TFT_RST);   // Uncomment to use option 2

float p = 3.1415926;

// Define the reference voltage for the Arduino (usually 5V)
const float referenceVoltage = 4.97;

// Number of calibration points
const int numPointsVin      = 11; 
const int numPointsVin_True = 11; 
const int numPointsCin      = 17; 


// Calibration points
float VinVoltagePoints[]     = {0.002, 0.087,  0.272,  0.454,  0.9177,   1.372,  1.8346,  2.292,  2.752,  3.209,  3.671};
float correspondingVin[]     = {0.0,   1.000,  3.010,  5.013,  10.084,  15.068,  20.123,  25.08,  30.01,  35.03,  40.09};

float VinTrueVoltagePoints[] = {0.0,  0.088,  0.2719,  0.4544,  0.9188, 1.3662,  1.8230, 2.2956, 2.7562, 3.2087, 3.6664};
float correspondingVinTrue[] = {0.0,  1.008,   3.017,   5.015,  10.101,  15.02,  20.035,  25.16,  30.13,  35.08,  40.11};

float CinVoltagePoints[]     = {0.0002,0.0008, 0.0081, 0.0592, 0.1374, 0.2925, 0.4479, 0.6011, 0.7559, 0.9081, 1.0584, 1.2096, 1.3664, 1.5088, 1.8092, 2.1166, 2.5973};
float correspondingCin[]     = {0.0,  0.088,  0.163,   0.497,   1.007,  2.023,  3.048,  4.055,  5.066,  6.080,  7.077,  8.075,  9.082, 10.030, 12.010, 14.022, 17.030};

// The more point is taken the more accurate measured values,but with more memory usage.


//CONSTANTS
#define MAX_Current   1700.0f   // 17.00A  (stored as x100)
#define MAX_Power     3000.0f   // 300.00W (stored as x10)
#define MAX_Resistor  999.0f   // 999ohm (stored as x1)
//variables
float VIN    = 0;
float VIN_True  = 0;
float Volt   = 0;
float CIN    = 0; 
float TEMP   = 0;
float Power  = 0;
float Energy = 0;
unsigned long previousMillis = 0;
unsigned long loop_delay = 100;
unsigned long currentMillis = 0;
unsigned long startTime = 0;
int hours   = 0;
int minutes = 0;
int seconds = 0;
int Steps   = 0;
int selectedDigit = 2;     // 0 → 2
volatile int32_t I_Sett = 000;   // 0–2000  (÷100 = amps,  0.00–20.00 A)  
volatile int32_t P_Sett = 000;   // 0–3000  (÷10 = wats,   0.00–300.00 W)
volatile int32_t R_Sett = 999;   // 0–999   (÷1 = ohms,    0–1000 ohm)



// Thermistor Steinhart-Hart coefficients (specific to your thermistor, adjust if needed)
const float A = 1.009249522e-03;
const float B = 2.378405444e-04;
const float C = 2.019202697e-07;

// Temperature thresholds for fan control
const float tempStart = 30.0;     // Temperature at which the fan starts (°C)
const float tempMax = 50.0;       // Temperature at which the fan reaches full speed (°C)
const float R_FIXED = 9979.0;    // Fixed resistor value (10k ohms)
float tempCelsius;

// PID Constants
float kp = 0.01, ki = 1.50, kd = 0.000;

// PID Variables
float error = 0, previousError = 0, integral = 0, derivative = 0;
float pidOutput = 0;


//Latching Parameters
bool DSG = 0;
bool Sett = 0;
bool CC = 1;
bool CP = 0;
bool CR = 0;
bool Calc_energy = 0;



OneButton button1;
OneButton button2;
Adafruit_MCP4728 mcp;
RotaryDecoder decoder = RotaryDecoder(ROTARY_A_PIN, ROTARY_B_PIN, INPUT_PULLUP, false);



void setup() {
  // setup OneButton
  Serial.begin(9600);               //for testing
  pinMode(Fan, OUTPUT);
  pinMode(OFF_Mode, OUTPUT);
  pinMode(VinMode, INPUT_PULLUP);
  button1.setup(Mode_Start,   INPUT_PULLUP, true);
  button2.setup(Digit_change, INPUT_PULLUP, true);
  attachInterrupt(digitalPinToInterrupt(ROTARY_A_PIN), rotaryISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ROTARY_B_PIN), rotaryISR, CHANGE);
    
  // Initialize MCP4728 DAC
  if (!mcp.begin()) {
    while (1);
  }

  // Configure MCP4728 (all channels to zero initially)
  mcp.setChannelValue(MCP4728_CHANNEL_A, 0, MCP4728_VREF_INTERNAL, MCP4728_GAIN_2X);
  mcp.saveToEEPROM();

  analogReadResolution(12);         // Changing the ADC resolution to 12 bit

  // link the button 1 functions.
  button1.attachClick(click1);
  button1.attachDoubleClick(doubleclick1);
  button1.attachLongPressStart(longPressStart1);
  // link the button 2 functions.
  button2.attachClick(click2);
  button2.attachLongPressStart(longPressStart2);
  
  // if the display has CS pin try with SPI_MODE0
  tft.init(240, 240, SPI_MODE0);    // Init ST7789 display 240x240 pixel

  tft.setRotation(2);               // if the screen is flipped, modify this command
  tft.setTextWrap(false);
  tft.fillScreen(ST77XX_BLACK);
  tft.setFont();
  tft.setTextSize(3);               // Set text size. We are using custom font so you should always set text size as 0
  tft.setCursor(15, 70);            // Set position (x,y)
  tft.setTextColor(ST77XX_WHITE);   // Set color of text. We are using custom font so there is no background color supported
  tft.println(" Elec Load");    // Print a text or value
  tft.setCursor(20, 120);
  tft.print("Smile Dude:)");
  delay(1000); 
  tft.setCursor(160, 220);
  tft.print("M2F"); 
  delay(500);
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(5, 10);
  tft.print("Mode:");
  tft.setCursor(95, 10);
  tft.print("CC");
  tft.setTextColor(ST77XX_RED);
  tft.setCursor(170, 10);
  tft.print("OFF");
  tft.setTextColor(0x0638);
  tft.setCursor(5, 40);
  tft.print("Set=");
  tft.setCursor(170, 40);
  tft.print("amp");
  tft.setTextColor(ST77XX_GREEN);
  tft.setCursor(0, 85);
  tft.print("Volt:");
  tft.setCursor(223, 85);
  tft.print("V");
  tft.setTextColor(ST77XX_CYAN);
  tft.setCursor(0, 120);
  tft.print("Curr:");
  tft.setTextColor(ST77XX_MAGENTA);
  tft.setCursor(5, 155);
  tft.print("Pwr:");
  tft.setCursor(223, 155);
  tft.print("W");
  tft.setTextColor(0xFB36);
  tft.setCursor(5, 190);
  tft.print("Ene:");
  tft.setCursor(205, 190);
  tft.print("wh");
  tft.setTextColor(0xDF00);
  tft.setCursor(220, 218);
  tft.print("C");

  tft.drawRoundRect(0, 0, 240, 70, 10, ST77XX_WHITE);
  tft.drawCircle(210, 220, 4, 0xDF00);

  digitalWrite(OFF_Mode,HIGH);
}


void loop() {
  // keep watching the push button:
  button1.tick();
  button2.tick();
  handleEncoder();
  
  
  currentMillis = millis();
  mode_calc();
  if (currentMillis - previousMillis >= loop_delay)
  {
    Safety();
    get_values();
    FanControl();
    display_data();
    previousMillis = currentMillis;
  }
}
