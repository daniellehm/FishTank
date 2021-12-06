#include <dht.h>
#include <Wire.h> // Library for I2C communication
#include <LiquidCrystal_I2C.h> // Library for LCD - https://www.makerguides.com/character-i2c-lcd-arduino-tutorial/

// Pins
#define DHT11_PIN 2 //digital
#define WATER_SENSOR 3 //analog
#define LIGHT_SENSOR 2 //analog
#define HEART 0
#define SKULL 1
#define LOCK 2

// LCD (find address using i2c tool - 0x27)
LiquidCrystal_I2C lcd = LiquidCrystal_I2C(0x27, 20, 4);
byte Lock[] = {
    B01110,
    B10001,
    B10001,
    B11111,
    B11011,
    B11011,
    B11111,
    B00000
};

byte Skull[] = {
    B00000,
    B01110,
    B10101,
    B11011,
    B01110,
    B01110,
    B00000,
    B00000
};

byte Heart[] = {
    B00000,
    B01010,
    B11111,
    B11111,
    B01110,
    B00100,
    B00000,
    B00000
};

// Temp reader setup
dht DHT;

void setup() {
    // put your setup code here, to run once:
    Serial.begin(9600);
    lcd.init();
    lcd.backlight();
  
    // Create new characters
    lcd.createChar(HEART, Heart);
    lcd.createChar(SKULL, Skull);
    lcd.createChar(LOCK, Lock);
}


void displayIcons(int numOfIcons, int Icon, int Limit) {
    if (numOfIcons == 0){
        lcd.write(SKULL);
    }
    else{
        for(int i = 0; i < numOfIcons; i++){
            lcd.write(Icon);
            if (i >= Limit){
              break;
            }
        }
        lcd.print("           ");
    }
}

void displayWaterError() {
    lcd.setCursor(0, 0);
    displayIcons(20, LOCK, 20);
    lcd.setCursor(0, 1);
    lcd.print("      WARNING       ");
    lcd.setCursor(0, 2);
    lcd.print("    CHECK WATER     ");
    lcd.setCursor(0, 3);
    displayIcons(20, SKULL, 20);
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
   
    // Display warning 
    if (waterLevel < 5 || DHT.temperature > 30)
    {
         displayWaterError();
    }
    else
    {
        //Display the water temp, humidity, the light and water level
        lcd.setCursor(0, 0);
        lcd.print("Water Level: ");
        displayIcons(waterLevel/20, HEART, 4);
        
        lcd.setCursor(0, 1);
        lcd.print("Temperature: ");
        displayIcons((100-DHT.temperature)/20, HEART, 4);
    
        lcd.setCursor(0, 2);
        lcd.print("Humidity: ");
        displayIcons((100-DHT.humidity)/20, HEART, 4);
        
        lcd.setCursor(0, 3);
        lcd.print("Light level: ");
        displayIcons(lightLevel/20, HEART, 4);
      
    }
}
