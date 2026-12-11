# Automatic Traffic Control System (Arduino Uno)

A model four-way junction that adjusts its signals according to which roads have vehicles.

## Features
- One IR sensor per road
- Roads with no waiting vehicle are skipped
- Green lasts at least 5 s and is extended while vehicles keep arriving
- Limited to 20 s when another road is waiting
- Yellow and all-red intervals between changes
- Non-blocking timing with `millis()`
- Current green road shown on the Serial Monitor (9600 baud)

## Components
Arduino Uno, 4 IR obstacle sensor modules, 4 red, 4 yellow and 4 green LEDs, 12 resistors (220 ohm), breadboard, jumper wires.

## Wiring
| Road | Red | Yellow | Green | IR sensor OUT |
|---|---|---|---|---|
| North | D2 | D3 | D4 | A0 |
| East | D5 | D6 | D7 | A1 |
| South | D8 | D9 | D10 | A2 |
| West | D11 | D12 | D13 | A3 |

Connect each LED through a resistor to GND. Power the sensors from 5V and GND.

## Run
Open `AutomaticTrafficControl.ino` in the Arduino IDE, select Arduino Uno and the port, then upload.

## Limitations
- A single sensor detects presence, not the number of vehicles.
- A failed or disconnected sensor can leave its road unserved.
- Classroom prototype only, not for real roads.

## Note
This is a rebuilt version of an earlier academic project whose original files were lost.
