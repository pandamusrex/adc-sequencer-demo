#include "ADS1X15.h"
 
ADS1115 ADS(0x48);
 
int didConnect;
int beat;

int16_t adcValue;
int delayMilliseconds;

void setup() 
{
  didConnect = 0;
  beat = 0;
  adcValue = 0;
  delayMilliseconds = 250;

  Serial.begin(115200);
  Serial.println(__FILE__);
  Serial.print("ADS1X15_LIB_VERSION: ");
  Serial.println(ADS1X15_LIB_VERSION);
 
  Wire.begin(); // See https://github.com/RobTillaart/ADS1X15/issues/85#issuecomment-2443910267

  if (!ADS.begin()) {
    Serial.print("ADC BEGIN FAILED: INVALID ADDRESS?");
  }
  else if (!ADS.isConnected()) {
    Serial.print("ADC NOT FOUND AT ADDRESS");
  }
  else {
    ADS.setGain(1);
  
    pinMode(2, OUTPUT);
    pinMode(3, OUTPUT);
    pinMode(4, OUTPUT);
    pinMode(5, OUTPUT);
    digitalWrite(2, HIGH);
    digitalWrite(3, HIGH);
    digitalWrite(4, HIGH);
    digitalWrite(5, HIGH);

    didConnect = 1;
  }
}
 
 
void loop() 
{
  if (didConnect == 1) {
    adcValue = ADS.readADC(0); // -3 to 32767
    Serial.print("\tAnalog0: ");
    Serial.print(adcValue);
    Serial.println();
  }

  digitalWrite(2, beat == 0 ? HIGH : LOW);
  digitalWrite(3, beat == 1 ? HIGH : LOW);
  digitalWrite(4, beat == 2 ? HIGH : LOW);
  digitalWrite(5, beat == 3 ? HIGH : LOW);

  delayMilliseconds = 0;
  if ( adcValue > 0 ) {
    // Scale max adcValue to 1 sec (60 bpm)
    delayMilliseconds = (int) (1000. * adcValue / 32767);
  }

  delay(delayMilliseconds);

  beat = beat + 1;
  if ( beat > 3 ) {
    beat = 0;
  }
}