// import library
#include <Servo.h>
#include <Stepper.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // Set I2C address, 16 columns x 2 rows

const int joyButton = 6;  // Joystick button connected to digital pin 6
const int relayPin = 5;   // Relay module connected to digital pin 5
const int LDR_THRESHOLD = 300; // set threshold to activate relay
int buttonState = 0;      // Current joystick button state
int lastButtonState = HIGH; // Last joystick button state
bool relayState = false;    // current relay/LED state
bool manualMode = false;    // set condition for relay specific task
// set stepper motor pin and step
const int stepsPerRevolution = 2038 ;               // the numer of step in 1 revolution according to 28BYJ-48 
Stepper myStepper(stepsPerRevolution, 8, 10,9,11);  // initialize the stepper library on pins 8 through 11: 
float stepPerangle = 5.66111111;                    // step per angle 
float anGle = 1;                                    // set angle per turn

//horizontal stepper(BOTTOM SERVO)
int stepperh = 0;             //assign 0 degree
int stepperhLimitHigh = 360;  //maximum range of servo is 180 degree(it is variable you can also change)
int stepperhLimitLow = 0;     //minimum range of servo is 10 degree(it is variable you can also change)

Servo servoverti;             // vertical servo(TOP SERVO) 
int servov = 0;               // vertical servo angle
int servovLimitLow = 0;       // set min degree (can change)
int servovLimitHigh = 180;    // set max degree (can change)


#define ldrtopr 55 //top right LDR A1 pin
#define ldrtopl 56 //top left LDR A2 pin

#define ldrbotr 54 // bottom right LDR A0 pin
#define ldrbotl 57 // bottom left LDR A3 pin

 void setup() {
  pinMode(relayPin, OUTPUT); // Set relay pin as output
  pinMode(joyButton, INPUT_PULLUP); // Joystick button usually active LOW
  servoverti.attach(7); // vertical servo connected to arduino pin 7
  servoverti.write(-115);  // move vertical servo to 0 degree 
  delay(500);           // delay
  Serial.begin(9600);   // set communication speed to 9600
  digitalWrite(relayPin, LOW); // Start with relay OFF
  lcd.init();        // initialize LCD
  lcd.backlight();   // turn on backlight
  lcd.setCursor(0,0);
  lcd.print("Irradiance:"); // set static text
 }

void loop()
{
  servov = servoverti.read(); // read angle of vertical servo motor
  buttonState = digitalRead(joyButton); // Read joystick button state
  int topl = analogRead(ldrtopl); // read analog values from top left LDR
  int topr = analogRead(ldrtopr); // read analog values from top right LDR
  int botl = analogRead(ldrbotl); // read analog values from bottom left LDR
  int botr = analogRead(ldrbotr); // read analog values from bottom right LDR
  
  int avgtop = (topl + topr) / 2;   // average of top LDRs
  int avgbot = (botl + botr) / 2;   // average of bottom LDRs
  int avgleft = (topl + botl) / 2;  // average of left LDRs
  int avgright = (topr + botr) / 2; // average of right LDRs
  int avgall = (avgtop + avgbot)/2; // average of all LDRs
  int irradiancePercent = map(avgall, 0, 1023, 0, 100); // map average value of all LDRs to 0-100% Irradiance


  lcd.setCursor(0,1);
  if (irradiancePercent < 10) lcd.print("  "); // Clear extra digits
  else if (irradiancePercent < 100) lcd.print(" "); // Clear extra digits
  lcd.setCursor(0,1);
  lcd.print(irradiancePercent); // Show Irradiance percentage
  lcd.print(" %");

  if (avgtop < avgbot)              // if lignt have more on bottom of solar cell
  {
    servoverti.write(servov -1 );    // move vertical servo down
    if (servov > servovLimitHigh)   // if servo reach max angle that we set
     { 
      servov = servovLimitHigh;     // lock servo angle to max value that we set
     }
    delay(8);                       // delay
  }
  else if (avgbot < avgtop)         // if lignt have more on top of solar cell
  {
    servoverti.write(servov +1 );    // move vertical servo up
    if (servov < servovLimitLow)    // if servo reach min angle that we set
  {
    servov = servovLimitLow;        // lock servo angle to min value that we set
  }
    delay(8);                       // delay
  }
  else 
  {
    servoverti.write(servov);       // stay still
  }
  
  if (avgleft > avgright)               // if light have more on left side of solar cell
  {
    myStepper.setSpeed(1);              // set speed to 360 degree per minute
    myStepper.step(1);                  // move stepper 1 step forward
    delay(8);
  }
  else if (avgright > avgleft)
  {
    myStepper.setSpeed(1);              // set speed to 360 degree per minute
    myStepper.step(-1);                 // move stepper 1 step backward
    delay(8);
  }
  delay(50);
   // Detect joystick press (rising edge)
  if (buttonState == LOW && lastButtonState == HIGH) { // if button is pressed in this loop but not pressed in last loop
      manualMode = !manualMode;      // toggle manual mode
      if (manualMode) {
          relayState = true;         // when manual mode activated, turn relay on
      } else {
          relayState = false;        // manual mode off, reset relay
      }
  }
  lastButtonState = buttonState; // Update state for next loop
  // LDR automatic control (only if not in manual mode)
  if (!manualMode) {
      if (avgall < LDR_THRESHOLD) { // if average LDRs is less than threshold(too dark)
          relayState = true;  // turn ON if too dark
      } else {
          relayState = false; // turn OFF if bright enough
      }
  }



  // Set relay output 
  digitalWrite(relayPin, relayState ? HIGH : LOW);

  delay(20);
 
}
