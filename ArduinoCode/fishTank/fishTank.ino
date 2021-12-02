
#include <Servo.h>
#include <dht.h>

// Pin definition
#define SERVO_PIN 2
#define DHT11_PIN 7
#define WATER_SENSOR 8
#define LIGHT_SENSOR 9
#define SOUND_SENSOR 10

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
  servo.attach(9);
  Serial.begin(9600);
}

void triggerServo(void){
  Serial.print("Triggered:");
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
  Serial.println("L");
  Serial.println(lightLevel); 

  // Read the sound sensor
  float soundLevel = analogRead(SOUND_SENSOR);
  Serial.println("S");
  Serial.println(soundLevel); 

  // If serial data is available 
  if (Serial.available() > 0) {
    // Read the incoming byte
    int incomingByte = Serial.read();

    // Check to see if auto feeding triggered
    if (incomingByte == 'f'){
      Serial.print("FUCKFUCKFUCK");
      triggerServo();
    }
    Serial.print("I received: ");
    Serial.println(incomingByte, DEC);
  }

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
