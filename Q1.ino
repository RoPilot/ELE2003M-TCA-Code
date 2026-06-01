#include <LiquidCrystal_I2C.h> 

LiquidCrystal_I2C lcd(0x20, 16, 2); // ADDRESS, COLS, ROWS

#define echoPin 4 // PRE-DEFINE PIN FOR ECHO
#define trigPin 5 // PRE-DEFINE PIN FOR TRIGGER

long duration; // SETUP VARIABLE FOR DURATION OF PING
int distance; // SETUP VARIABLE FOR CALCULATING DISTANCE
			

void writeLCD(String msg1, int dist){
  
  lcd.clear(); // RESET
  
  lcd.setCursor(0, 0); // PLACE CURSOR TOP LEFT
  lcd.print(msg1); // WRITE MESSAGE
  
  lcd.setCursor(0,1); // PLACE CURSOR BOTTOM LEFT
  lcd.print(dist); // WRITE DISTANCE VALUE
  lcd.print("cm"); // CONCATENATE WITH "CM"
  
  lcd.setCursor(8, 1); // PLACE CURSOR HALFWAY BOTTOM
  lcd.print(dist / 100); // CONVERT TO METERS
  lcd.print("m"); // CONCATENATE WITH "M"
  
}

void setup()
{
  
  Serial.begin(9600); // START SERIAL COMMS AT BAUD 9600
  
	lcd.init(); // INITIALISE THE LCD AT SERIAL PORT SPECIFIED
	lcd.backlight(); // TURN ON BACKLIGHT OF LCD

	pinMode(trigPin,OUTPUT); // DEFINE PIN TYPE TRIGGER TO OUTPUT
	pinMode(echoPin, INPUT); // DEFINE PIN TYPE ECHO TO INPUT

}

void loop()
{
  // SEND A SHORT PULSE TO TRIG PIN TO START
	digitalWrite(trigPin, LOW);
  delay(2);
	digitalWrite(trigPin, HIGH);
  delay(2);
	digitalWrite(trigPin, LOW);

  // MEASURE THE TIME FOR THE SOUND TO TRAVEL TO AND FRO THE SENSOR
	duration = pulseIn(echoPin, HIGH); 
  
  // CONVERT THE TIME TO DISTANCE
	distance = duration * 0.0344 / 2;
  
  // RECORD IN SERIAL MONITOR
	Serial.println("Measurement Taken");

  // DISPLAY RESULT ONTO LCD DISPLAY VIA FUNCTION
	writeLCD("Distance:", distance);

  delay(500); // WAIT .5 SECONDS BEFORE RE-RUNNING

  
}
