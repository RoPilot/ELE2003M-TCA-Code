#define redPin 4
#define greenPin 6
#define bluePin 7

// FUNCTION TO CHANGE COLOUR
void setColour(int red, int green, int blue)
{
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}

void setup()
{
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

void loop()
{
  setColour(255, 0, 0);      // RED
  delay(1000);

  setColour(255, 127, 0);    // ORANGE
  delay(1000);

  setColour(255, 255, 0);    // YELLOW
  delay(1000);

  setColour(0, 255, 0);      // GREEN
  delay(1000);
  
  setColour(0, 206, 209);    // TURQUOISE
  delay(1000);

  setColour(0, 0, 255);      // BLUE
  delay(1000);

  setColour(75, 0, 130);     // INDIGO
  delay(1000);

  setColour(148, 0, 211);    // VIOLET
  delay(1000);
  
  setColour(255, 20, 147);   // PINK
  delay(1000);
  
}