
#include <Servo.h>
#include <dht.h>
#include <pitches.h>

// Pin definition
#define SERVO_PIN 2  //digital 
#define DHT11_PIN 7 //digital
#define WATER_SENSOR 8 //analog
#define LIGHT_SENSOR 9 //analog
#define SOUND_SENSOR 10 //analog
#define BUZZER_OUT 8 //digital
#define RED_LED 10 //digital
#define GREEN_LED 11 //digital
#define BLUE_LED 12 //digital

// Servo setup
Servo servo;
int servoActivated = 0;

// Temp reader setup
dht DHT;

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

void loop() {
  
  // Read the temp/humidity sensor data and output via serial
  int chk = DHT.read11(DHT11_PIN);
  if ((DHT.temperature > -999) && (DHT.humidity > -999)) 
  {
    Serial.println("T");
    Serial.println(DHT.temperature);
    Serial.println("H");
    Serial.println(DHT.humidity);
  }

  //Read the water level sensor data
  float waterLevel = analogRead(WATER_SENSOR)/1024.0*100.0;
  Serial.println("W");
  Serial.println(waterLevel); 

  //Read the LDR sensor
  float lightLevel = analogRead(LIGHT_SENSOR)/1024.0*100.0;
  float lightLevelDisplay = analogRead(LIGHT_SENSOR)/1024.0*250.0;
  Serial.println("L");
  Serial.println(lightLevel); 
  turnOnLed(0, 0, 255-int(lightLevelDisplay));
  

  // Read the sound sensor
  float soundLevel = analogRead(SOUND_SENSOR);
  Serial.println("S");
  Serial.println(soundLevel); 


  // Filter out any noise by setting a time buffer
  if ( (millis() - lastDebounceTime) > debounceDelay) {
    
    // Move the servo between the two angles based
    // on the button input 
    if (digitalRead(SERVO_PIN))
    {
        triggerServo();
        playSong();
    } 
    // Reset debouncing check
    lastDebounceTime = millis(); //set the current time
  }
    
}
