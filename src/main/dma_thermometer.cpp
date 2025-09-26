#include "dma.h"
#include <math.h>

// Converts a 12-bit ADC reading to °C using a voltage divider.
double rawToTempC(uint16_t raw12) {
  double v = raw12 * (V_SUPPLY / 4095.0);
  if (v <= 0.0 || v >= V_SUPPLY) return NAN;
  double Rt = RESISTOR * v / (V_SUPPLY - v);     
  double tempK = 1.0 / ((1.0 / T0_K) + (log(Rt / RESISTOR) / BETA));
  return tempK - 273.15;
}

// Logs all samples, computes avg voltage and avg °C from valid readings; 
// returns avg °C.
float processMinute() {
  Serial.println("\nAll 100 samples:");
  uint32_t sumRaw = 0;
  double sumTemp = 0.0;
  uint16_t minRaw = 0xFFFF, maxRaw = 0;
  uint16_t validT = 0;

  for (uint16_t i = 0; i < TOTAL_SAMPLES; ++i) {
    uint16_t r = allSamples[i] & 0x0FFF;
    double v = r * (V_SUPPLY / 4095.0);
    double t = rawToTempC(r);

    Serial.print("#");
    Serial.print(i);
    Serial.print(" raw=");
    Serial.print(r);
    Serial.print(" V=");
    Serial.print(v, 4);
    Serial.print(" C=");
    if (isnan(t)) Serial.println("NaN");
    else { Serial.println(t, 2); sumTemp += t; validT++; }

    sumRaw += r;
    if (r < minRaw) minRaw = r;
    if (r > maxRaw) maxRaw = r;
  }

  double avgRaw = (double)sumRaw / TOTAL_SAMPLES;
  double avgVoltage = avgRaw * (V_SUPPLY / 4095.0);
  float avgTempC = validT ? (sumTemp / validT) : NAN;

  Serial.println("\nSummary:");
  Serial.print("V=");
  Serial.print(avgVoltage, 4);
  Serial.print(" Avg C=");
  if (isnan(avgTempC)){
    Serial.print("NaN");
  } else {
    Serial.print(avgTempC, 2);
  }
  Serial.println();
  return avgTempC;
}
