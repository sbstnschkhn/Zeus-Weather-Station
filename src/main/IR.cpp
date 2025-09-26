/*
 * IR.cpp — infrared receiver implementation 
 */

#include "IR.h"

int logList[32];
unsigned long startTime;
int endTime, end2Time;
int flagCode = 0;
int irPin;
bool irState = true;

// Initialize the IR receiver: configure pin & attach ISR
void IR_Init(int pin) {
  irPin = pin;
  pinMode(irPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(irPin), IR_Read, CHANGE);
}

// ISR: Capture pulses and classify bits until a frame or repeat condition is detected.
void IR_Read() {
  if (irState == true) {
    unsigned long lowTime = 0, highTime = 0, intervalTime = 0;
    int num = 0;
    while (digitalRead(irPin) == LOW) {
      startTime = micros();
      while (digitalRead(irPin) == LOW) {
        lowTime = micros();
      }
      intervalTime = lowTime - startTime;
      while (digitalRead(irPin) == HIGH) {
        highTime = micros();
        intervalTime = highTime - lowTime;
        if (intervalTime > 10000) {
          end2Time = millis();
          if (num == 32) {
            flagCode = 1;
            endTime = millis();
          }
          else if (num == 0 && end2Time - endTime > 300 && end2Time - endTime < 400) {
            flagCode = 2;
            endTime = millis();
          }
          return;
        }
      }
      if (intervalTime < 2000) {
        if (intervalTime < 700) {
          logList[num ++] = 0;
        }
        else {
          logList[num ++] = 1;
        }
      }
    }
  }
}

// Convert captured bits into a 32-bit value or repeat marker (0xFFFFFFFF).
// Resets flagCode (passed by reference) and reclaims bit buffer.
unsigned long IR_Decode(int &code) {
  unsigned long irData = 0;
  irState=false;
  if (code == 1) {
    code = 0;
    for (int i = 0; i < 32; i ++) {
      if (logList[i] == 0) {
        irData <<= 1;
      }
      else {
        irData <<= 1;
        irData ++;
      }
      logList[i] = 0;
    }
  }
  if (code == 2) {
    code = 0;
    irData = 0xffffffff;
  }
  return irData;
}

// Re-arm the decoder after processing a frame.
void IR_Release(){
  irState=true;
}

// Human-readable button name for debugging / logging.
const char* IR_GetButtonName(unsigned long code) {
  switch(code) {
    case BTN_POWER:   return "POWER";
    case BTN_C:       return "C";
    case BTN_MENU:    return "MENU";
    case BTN_1:       return "1";
    case BTN_TEST:    return "TEST";
    case BTN_2:       return "2";
    case BTN_PLUS:    return "PLUS";
    case BTN_3:       return "3";
    case BTN_BACK:    return "BACK";
    case BTN_4:       return "4";
    case BTN_REWIND:  return "REWIND";
    case BTN_5:       return "5";
    case BTN_PLAY:    return "PLAY";
    case BTN_6:       return "6";
    case BTN_SKIP:    return "SKIP";
    case BTN_7:       return "7";
    case BTN_0:       return "0";
    case BTN_8:       return "8";
    case BTN_MINUS:   return "MINUS";
    case BTN_9:       return "9";
    case REPEAT: return "REPEAT";
    default:          return "UNKNOWN";
  }
}

// Map raw IR code (or repeat marker) to the RemoteButton enum.
RemoteButton IR_GetButton(unsigned long code) {
  switch(code) {
    case BTN_POWER:   return BTN_POWER;
    case BTN_C:       return BTN_C;
    case BTN_MENU:    return BTN_MENU;
    case BTN_1:       return BTN_1;
    case BTN_TEST:    return BTN_TEST;
    case BTN_2:       return BTN_2;
    case BTN_PLUS:    return BTN_PLUS;
    case BTN_3:       return BTN_3;
    case BTN_BACK:    return BTN_BACK;
    case BTN_4:       return BTN_4;
    case BTN_REWIND:  return BTN_REWIND;
    case BTN_5:       return BTN_5;
    case BTN_PLAY:    return BTN_PLAY;
    case BTN_6:       return BTN_6;
    case BTN_SKIP:    return BTN_SKIP;
    case BTN_7:       return BTN_7;
    case BTN_0:       return BTN_0;
    case BTN_8:       return BTN_8;
    case BTN_MINUS:   return BTN_MINUS;
    case BTN_9:       return BTN_9;
    case REPEAT: return REPEAT;
    default:          return REPEAT;
  }
}