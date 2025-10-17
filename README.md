# adc-sequencer-demo

A quick little Arduino sketch I threw together to demonstrate how to use a Saelae logic analyzer / protocol analyzer for Modular Seattle in October 2025

## Wiring

- A4: SDA
- A5: SCL
- D2: LED 1
- D3: LED 2
- D4: LED 3
- D5: LED 4

- Pot between GND and +5V, with sweeper connected to A0 input on the ADS1115 module
- ADS1115 module SDA and SCA connected as prescribed above, VDD to 5V, GND to GND
- Tested with Arduino Uno R3

## Dependencies

- Rob Tillart ADS1X15 Library - https://github.com/RobTillaart/ADS1X15