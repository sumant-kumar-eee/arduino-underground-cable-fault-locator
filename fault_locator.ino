/*
 * Arduino Underground Cable Fault Locator
 * Author: Sumant Kumar (https://github.com/sumant-kumar-eee)
 * License: MIT
 *
 * Working principle:
 * The resistance of a cable is directly proportional to its length.
 * A resistor network models the underground cable, where each section
 * represents 1 km. When a fault (short circuit to ground) occurs at a
 * point along the cable, the voltage at the sensing node changes.
 * The Arduino reads this voltage, calculates the resistance up to the
 * fault point, converts it to distance, and shows it on a 16x2 LCD.
 *
 * Hardware:
 * - Arduino Uno
 * - 16x2 LCD (RS=12, E=11, D4=5, D5=4, D6=3, D7=2)
 * - Resistor network modelling cable sections (1 section = 1 km)
 * - Switches to simulate faults at different distances
 * - Sensing input on analog pin A0
 */

#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int SENSE_PIN = A0;          // Analog pin reading the cable node voltage
const float SUPPLY_VOLTAGE = 5.0;  // Arduino supply voltage (V)
const float SERIES_RESISTOR = 1000.0;   // Known series resistor (ohms)
const float RESISTANCE_PER_KM = 100.0;  // Cable resistance per km (ohms/km)
const float MAX_DISTANCE_KM = 10.0;     // Total modelled cable length (km)
const int FAULT_THRESHOLD = 1000;  // ADC reading above this = no fault (open)

// Average several ADC samples to reduce noise
int readSmoothedADC(int pin) {
  long sum = 0;
  const int samples = 20;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(pin);
    delay(2);
  }
  return (int)(sum / samples);
}

// Convert the sensed voltage to resistance up to the fault point.
// Voltage divider: Vout = Vsupply * R_fault / (R_series + R_fault)
// => R_fault = R_series * Vout / (Vsupply - Vout)
float resistanceToFault(float vout) {
  if (vout >= SUPPLY_VOLTAGE - 0.01) return -1.0;  // open circuit / no fault
  return SERIES_RESISTOR * vout / (SUPPLY_VOLTAGE - vout);
}

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  lcd.setCursor(0, 0);
  lcd.print("Cable Fault");
  lcd.setCursor(0, 1);
  lcd.print("Locator Ready");
  delay(1500);
  lcd.clear();
}

void loop() {
  int adc = readSmoothedADC(SENSE_PIN);
  float vout = adc * (SUPPLY_VOLTAGE / 1023.0);
  float rFault = resistanceToFault(vout);

  lcd.setCursor(0, 0);
  if (adc > FAULT_THRESHOLD || rFault < 0) {
    // No fault: cable is healthy
    lcd.print("No Fault        ");
    lcd.setCursor(0, 1);
    lcd.print("Cable OK        ");
    Serial.println("No fault detected");
  } else {
    // Fault detected: convert resistance to distance
    float distanceKm = rFault / RESISTANCE_PER_KM;
    if (distanceKm > MAX_DISTANCE_KM) distanceKm = MAX_DISTANCE_KM;

    lcd.print("Fault Detected  ");
    lcd.setCursor(0, 1);
    lcd.print("At: ");
    lcd.print(distanceKm, 1);
    lcd.print(" km     ");

    Serial.print("ADC=");
    Serial.print(adc);
    Serial.print("  Vout=");
    Serial.print(vout, 2);
    Serial.print("V  R_fault=");
    Serial.print(rFault, 1);
    Serial.print(" ohm  Distance=");
    Serial.print(distanceKm, 1);
    Serial.println(" km");
  }
  delay(500);
}
