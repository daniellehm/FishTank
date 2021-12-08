
#include <Servo.h>
#include <pitches.h>
#include <IRremote.hpp>

// Pin definition
#define SERVO_PIN 2  //digital 
#define LIGHT_SENSOR 9 //analog
#define SOUND_SENSOR 10 //analog
#define BUZZER_OUT 8 //digital
#define RED_LED 10 //digital
#define GREEN_LED 11 //digital
#define BLUE_LED 12 //digital
#define REMOTE_CONTROL 7 //digital

//Remote control setup
#define BUTTON_ZERO 0xE916FF00
#define BUTTON_ONE 0xF30CFF00
#define BUTTON_TWO 0xE718FF00
#define BUTTON_THREE 0xA15EFF00
#define BUTTON_FOUR 0xF708FF00
#define BUTTON_FIVE 0xE31CFF00
#define BUTTON_SIX 0xA55AFF00
#define BUTTON_SEVEN 0xBD42FF00
#define BUTTON_EIGHT 0xAD52FF00
#define BUTTON_NINE 0xB54AFF00

// Servo setup
Servo servo;
int servoActivated = 0;

// Debouncing of the button
long lastDebounceTime = 0;
long debounceDelay = 100;

void setup() {
  pinMode(SERVO_PIN, INPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);
  servo.attach(9);
  Serial.begin(9600);
  IrReceiver.begin(REMOTE_CONTROL, ENABLE_LED_FEEDBACK); // Start the receiver
}

void triggerServo(void){
  Serial.print("Servo Triggered:");
  if (servoActivated)
  {
    Serial.print(" Start\n");
    servo.write(180);
  }
  else
  {
    Serial.print(" End\n");
    servo.write(0);
  }
  servoActivated = !servoActivated;
}

void turnOnLed(int red, int green, int blue){
  analogWrite(RED_LED,   red);
  analogWrite(GREEN_LED, green);
  analogWrite(BLUE_LED,  blue);
}

void playSong(){
   // The melody array 
  int melody[] = {
    NOTE_FS5, NOTE_FS5, NOTE_D5, NOTE_B4, NOTE_B4, NOTE_E5, 
    NOTE_E5, NOTE_E5, NOTE_GS5, NOTE_GS5, NOTE_A5, NOTE_B5, 
    NOTE_A5, NOTE_A5, NOTE_A5, NOTE_E5, NOTE_D5, NOTE_FS5, 
    NOTE_FS5, NOTE_FS5, NOTE_E5, NOTE_E5, NOTE_FS5, NOTE_E5
  };

  // The note duration, 8 = 8th note, 4 = quarter note, etc.
  int durations[] = {
    8, 8, 8, 4, 4, 4, 
    4, 5, 8, 8, 8, 8, 
    8, 8, 8, 4, 4, 4, 
    4, 5, 8, 8, 8, 8
  };

  int songLength = sizeof(melody)/sizeof(melody[0]);

  Serial.println("Song starting");
  for (int thisNote = 0; thisNote < songLength; thisNote++){
      // determine the duration of the notes that the computer understands
      // divide 1000 by the value, so the first note lasts for 1000/8 milliseconds
      int duration = 1000/ durations[thisNote];
      tone(BUZZER_OUT, melody[thisNote], duration);
      // pause between notes
      int pause = duration * 1.3;
      delay(pause);
      // stop the tone
      noTone(BUZZER_OUT);
  }
  Serial.println("Song finished");
}

void serialEvent(){
    // Read all serial data available
    while (Serial.available()){
      // Get new character
      char inChar = (char)Serial.read();
      if (inChar == '1'){
        triggerServo();
        Serial.print("Autofeeding");
      }
    }
}

void strobeLightParty(int FadeSpeed){
    Serial.println("Lights starting");
    int r, g, b;
     // fade from blue to violet
    for (r = 0; r < 256; r++) { 
      analogWrite(RED_LED, r);
      delay(FadeSpeed);
    } 
    // fade from violet to red
    for (b = 255; b > 0; b--) { 
      analogWrite(BLUE_LED, b);
      delay(FadeSpeed);
    } 
    // fade from red to yellow
    for (g = 0; g < 256; g++) { 
      analogWrite(GREEN_LED, g);
      delay(FadeSpeed);
    } 
    // fade from yellow to green
    for (r = 255; r > 0; r--) { 
      analogWrite(RED_LED, r);
      delay(FadeSpeed);
    } 
    // fade from green to teal
    for (b = 0; b < 256; b++) { 
      analogWrite(BLUE_LED, b);
      delay(FadeSpeed);
    } 
    // fade from teal to blue
    for (g = 255; g > 0; g--) { 
      analogWrite(GREEN_LED, g);
      delay(FadeSpeed);
    }
    Serial.println("Lights finished");
} 

void triggerEmail()
{
    Serial.println("E");
}

void loop() {

  // Read remote data
  if (IrReceiver.decode()) {
      // If servo triggered 
      if (IrReceiver.decodedIRData.decodedRawData == BUTTON_ZERO)
      {
        Serial.println("FEED TIME");
        triggerServo();  
      }

      // If the song is triggered
      else if(IrReceiver.decodedIRData.decodedRawData == BUTTON_ONE)
      {
        Serial.println("SONG TIME");
        playSong();
        IrReceiver.begin(REMOTE_CONTROL, ENABLE_LED_FEEDBACK); // this is needed due to library bug
      }

      // If the strobe light is triggered
      else if(IrReceiver.decodedIRData.decodedRawData == BUTTON_TWO)
      {
        Serial.println("LIGHT TIME");
        strobeLightParty(2);
        IrReceiver.begin(REMOTE_CONTROL, ENABLE_LED_FEEDBACK); // this is needed due to library bug
      }

      // If party triggered
      else if(IrReceiver.decodedIRData.decodedRawData == BUTTON_THREE)
      {
         Serial.println("CARD TIME");
         triggerEmail();
         IrReceiver.begin(REMOTE_CONTROL, ENABLE_LED_FEEDBACK); // this is needed due to library bug
      }

      // If party triggered
      else if(IrReceiver.decodedIRData.decodedRawData == BUTTON_FOUR)
      {
        Serial.println("PARTY TIME");
        triggerServo();
        strobeLightParty(2);
        playSong();
        IrReceiver.begin(REMOTE_CONTROL, ENABLE_LED_FEEDBACK); // this is needed due to library bug
      }


      IrReceiver.resume(); 
  }
  

  //Read the LDR sensor and turn on LED accordingly
  float lightLevel = analogRead(LIGHT_SENSOR)/1024.0*100.0;
  float lightLevelDisplay = analogRead(LIGHT_SENSOR)/1024.0*250.0;
  turnOnLed(0, 0, 255-int(lightLevelDisplay));
  

  // Filter out any noise by setting a time buffer
  if ( (millis() - lastDebounceTime) > debounceDelay) {
    
    // Move the servo between the two angles based
    // on the button input 
    if (digitalRead(SERVO_PIN))
    {
        triggerServo();
    } 
    // Reset debouncing check
    lastDebounceTime = millis(); //set the current time
  }
    
}
