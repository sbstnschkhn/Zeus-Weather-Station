/**********************************************************************
  Filename    : Thermomter
  Description : Making a thermometer by thermistor.
  Auther      : www.freenove.com
  Modification: 2021/10/13
  Notes: To be used with the Thermistor from C_Tutorial.pdf, P. 124
**********************************************************************/
#include "thermometer.h"

float readThermometer() {
    int adcValue = analogRead(PIN_ADC0);                            //read ADC pin
    double voltage = (float)adcValue / 1023.0 * 3.3;                // calculate voltage
    double Rt = 10 * voltage / (3.3 - voltage);                     //calculate resistance value of thermistor
    double tempK = 1 / (1 / (273.15 + 25) + log(Rt / 10) / 3950.0); //calculate temperature (Kelvin)
    double tempC = tempK - 273.15;                                  //calculate temperature (Celsius)
    // Print details without relying on Arduino String to ease host-side tests
    Serial.print("Voltage: "); Serial.print(voltage); Serial.print("V,\t\t");
    Serial.print("Kelvins: "); Serial.print(tempK); Serial.print("K,\t");
    Serial.print("Temperature: "); Serial.print(tempC); Serial.println("C");
    return tempC;
}
