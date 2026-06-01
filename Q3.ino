#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x20, 16, 2); // ADDRESS, COLS, ROWS

#define inputPin A0 // PRE-DEFINE PIN FOR A0 INPUT V

float voltageInput = 0.0; // SETUP FLOAT VARIABLE FOR VOLTAGE INTO A0
float voltageReading = 0.0; // SETUP FLOAT VARIABLE FOR CALCULATED V0
float currentReading = 0.0; // SETUP FLOAT VARIABLE FOR CALCULATED I

float RA = 30000.0; // DIVIDER RESISTOR A
float RB = 7500.0; // DIVIDER RESISTOR B

void writeLCD(){
  
  lcd.clear(); // RESET
  
  // WRITE VOLTAGE MESSAGE
  lcd.setCursor(0,0); 
  lcd.print("VOLTAGE: ");
  lcd.print(voltageReading);
  lcd.print("V");
  
  // WRITE CURRENT MESSAGE
  lcd.setCursor(0,1);
  lcd.print("CURRENT: ");
  lcd.print(currentReading);
  lcd.print("A");
  
}

void setup() {
  
  Serial.begin(9600); // START SERIAL COMMS AT BAUD 9600
  
  lcd.init(); // INITIALISE THE LCD AT SERIAL PORT SPECIFIED
  lcd.backlight(); // TURN ON BACKLIGHT OF LCD
  
}

void loop() {
  
  // READ THGE ANALOG INPUT PIN A0, AND APPLY CONVERSION INTO VOLTAGE (0V - 5V)
  voltageInput = (analogRead(inputPin) * 5.0) / 1023.0;

  // COMPUTE BACK TO SUPPLY VOLTAGE AND CURRENT
  voltageReading = voltageInput / (RB / (RA + RB));
  currentReading = 1000 * (voltageReading / (RA + RB));

  // PRINT INPUT (0 - 1023) FOR DEBUGGING AND PROOF
  Serial.print("A0 V: ");
  Serial.println(analogRead(inputPin));
  
  // WRITE VALUES TO LCD DISPLAY
  writeLCD();

  delay(500);
}