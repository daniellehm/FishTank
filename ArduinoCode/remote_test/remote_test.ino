#include <IRremote.hpp>


#define BUTTON_EIGHT 0xAD52FF00
#define REMOTE_CONTROL 7 //digital


void setup(){
  Serial.begin(9600);
  IrReceiver.begin(REMOTE_CONTROL, ENABLE_LED_FEEDBACK); // Start the receiver
}

void loop(){
if (IrReceiver.decode()) {
      if(IrReceiver.decodedIRData.decodedRawData == BUTTON_EIGHT)
      {
        Serial.println("YAY");
      }
      Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);
      IrReceiver.resume(); // Enable receiving of the next value
  }
}
