// DEFINE PINS
#define enA 5
#define in1 4
#define in2 3

#define potPin A0


void setup() {
  
  pinMode(enA, OUTPUT); // DEFINE PIN TYPE ENA TO OUTPUT
  pinMode(in1, OUTPUT); // DEFINE PIN TYPE IN1 TO OUTPUT
  pinMode(in2, OUTPUT); // DEFINE PIN TYPE IN2 TO OUTPUT

  Serial.begin(9600); // START SERIAL COMMS AT BAUD 9600
}

void loop() {
  int potValue = analogRead(A0);  // READ POTENTIOMETER VALUE (0-1023)

  // CHECK IF POTENTIOMETER ON LEFT SIDE OF CENTRE
  if (potValue < 500) {
    int speed = map(potValue, 500, 0, 0, 255); // MAP RANGE (500 - 0) TO RANGE (0 - 255)

    // SET DIRECTION TO REVERSE
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    
    // WRITE SPEED VALUE MAPPED
    analogWrite(enA, speed);
  }
  
  // CHECK IF POTENTIOMETER ON RIGHT SIDE OF CENTRE
  else if (potValue > 524) {
    int speed = map(potValue, 524, 1023, 0, 255); // MAP RANGE (524 - 1023) TO RANGE (0 - 255)

    // SET DIRECTION TO FORWARDS
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    
    // WRITE SPEED VALUE MAPPED
    analogWrite(enA, speed);
  }
  
  // DEADBAND (i.e NO SPEED)
  else {
    analogWrite(enA, 0);
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
  }

  // SMALL DELAY
  delay(10);
}