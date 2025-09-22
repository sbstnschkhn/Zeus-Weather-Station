  /**********************************************************************
  Filename    : Infrared Remote Control
  Description : Decode the infrared remote control and print it out through the serial port.
  Auther      : www.freenove.com
  Modification: 2021/10/13
**********************************************************************/
#include "IR.h"
#define IR_Pin 17

void setup() {
  Serial.begin(115200);
  IR_Init(IR_Pin);
}

void loop() {
  if(flagCode){
    unsigned long irValue = IR_Decode(flagCode);
    RemoteButton button = IR_GetButton(irValue);
    const char* buttonName = IR_GetButtonName(irValue);
    
    Serial.print("Code: 0x");
    Serial.print(irValue, HEX);
    Serial.print(" - Button: ");
    Serial.println(buttonName);
    
    IR_Release();
  }
}
