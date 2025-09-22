#ifndef __IR_H__
#define __IR_H__

#include <Arduino.h>

extern int flagCode;

// Remote control button codes
enum RemoteButton {
  BTN_POWER = 0xFFA25D,
  BTN_C = 0xFFB04F,
  BTN_MENU = 0xFFE21D,
  BTN_1 = 0xFF30CF,
  BTN_TEST = 0xFF22DD,
  BTN_2 = 0xFF18E7,
  BTN_PLUS = 0xFF02FD,
  BTN_3 = 0xFF7A85,
  BTN_BACK = 0xFFC23D,
  BTN_4 = 0xFF10EF,
  BTN_REWIND = 0xFFE01F,
  BTN_5 = 0xFF38C7,
  BTN_PLAY = 0xFFA857,
  BTN_6 = 0xFF5AA5,
  BTN_SKIP = 0xFF906F,
  BTN_7 = 0xFF42BD,
  BTN_0 = 0xFF6897,
  BTN_8 = 0xFF4AB5,
  BTN_MINUS = 0xFF9867,
  BTN_9 = 0xFF52AD,
  BTN_UNKNOWN = 0xFFFFFFFF
};

void IR_Init(int pin);
unsigned long IR_Decode(int &code);
void IR_Release();
const char* IR_GetButtonName(unsigned long code);
RemoteButton IR_GetButton(unsigned long code);

void IR_Read();

#endif
