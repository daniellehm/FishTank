#include <dht.h>
#include <Wire.h> // Library for I2C communication
#include <LiquidCrystal_I2C.h> // Library for LCD - https://www.makerguides.com/character-i2c-lcd-arduino-tutorial/
#include "DFRobot_PH.h" // https://wiki.dfrobot.com/Gravity__Analog_pH_Sensor_Meter_Kit_V2_SKU_SEN0161-V2

// Pins
#define DHT11_PIN 2 //digital
#define WATER_SENSOR 3 //analog
#define LIGHT_SENSOR 2 //analog
#define SOUND_SENSOR 1 //analog
#define PH_SENSOR 0 //analog
#define HEART 0
#define SKULL 1
#define LOCK 2

// LCD updater 
#define UPDATE_MAX 1
int  lcd_update_rate = 0;
bool showingStats  = true;

// Ph meter calibration value
float calibration_value = 21.34 - 1.5;
DFRobot_PH ph;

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
        int i = 0;
        for(; i < numOfIcons; i++){
            lcd.write(Icon);
            if (i >= Limit){
              break;
            }
        }
        if (numOfIcons < Limit){
          for (; i < Limit; i ++){
            lcd.print(" ");
          }
        }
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


void displaySecurityAlert(){
    lcd.setCursor(0, 0);
    displayIcons(20, SKULL, 20);
    lcd.setCursor(0, 1);
    lcd.print("      WARNING       ");
    lcd.setCursor(0, 2);
    lcd.print("   STRANGER ALERT   ");
    lcd.setCursor(0, 3);
    displayIcons(20, SKULL, 20);
}

float getSmoothedPH(){
  // https://circuitdigest.com/microcontroller-projects/arduino-ph-meter
  int phval = 0; 
  unsigned long int avgval; 
  int buffer_arr[10], temp;
  for (int i = 0; i < 10; i++)
  {
      buffer_arr[i] = analogRead(PH_SENSOR);
      delay(30);
  }
  for (int i = 0; i < 9; i++)
  {
      for (int j = i + 1; j < 10; j++)
      {
          if (buffer_arr[i] > buffer_arr[j])
          {
              temp = buffer_arr[i];
              buffer_arr[i] = buffer_arr[j];
              buffer_arr[j] = temp;
          }
      }
  }
  avgval = 0;
  for (int i = 2; i < 8; i++)
      avgval += buffer_arr[i];
  float volt = (float)avgval * 5.0 / 1024 / 6;
  float ph_act = -5.70 * volt + calibration_value;
  return ph_act;
}

void loop() {

    lcd_update_rate += 1;
  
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
    Serial.println(lightLevel*5.0); 

     // Read the sound sensor
    float soundLevel = analogRead(SOUND_SENSOR);
    Serial.println("S");
    Serial.println(soundLevel); 

    // Read the pH value of the water
    float phValue = getSmoothedPH();
    Serial.println("P");
    Serial.println(phValue); 

   
    // Display warning 
    if (lcd_update_rate > UPDATE_MAX)
    {
        lcd_update_rate = 0;
      
        if (soundLevel > 400)
        {
//            displaySecurityAlert();
//            showingStats = false;
        }
//        else if (waterLevel < 5 || DHT.temperature > 30)
//        {
//             displayWaterError();
//             showingStats = false;
//        }
        else
        { 
            // if going from warning to stats
            if (!showingStats)
            {
                lcd.clear();
                showingStats == true;
            }
            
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
            lcd.print("Light:");
            displayIcons(lightLevel/20*5, HEART, 4);

            lcd.print(" pH:");
            lcd.print(phValue);
        }
    }

    
}
