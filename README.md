# conveyor-belt-scanner
IR Break-Beam scanner for conveyor belt that announces count using DFPlayer Mini through speaker.

![Prototype in 3D-printed housing](images/build.jpg)

## How it works
An IR break-beam sensor detects each item passing through the beam. The Arduino adds one to the count and plays the matching audio file through a DFPlayer Mini and speaker, so the count is announced aloud. Holding the reset button for 3 seconds sets the count to zero and plays the associated reset audio file. The counter stops at 50 items.

## Components
- Arduino Uno/compatible board (LAFVIN)
- IR Break-Beam Sensor
- DFPlayer Mini MP3 Module
- 32GB microSD card
- Speaker
- Push button
- Two 1 kiloOhm resistors
- Two 5 kiloOhm resistors (in parallel)
- Breadboard, jumper wires, 3D printed housing

## Circuit Schematic
![Circuit schematic](images/schematic.png)

## Software
- Library: DFRobotDFPlayerMini (SoftwareSerial is built in)
- Open `conveyor_belt/conveyor_belt.ino` in the Arduino IDE and upload.
- SD card audio: Audio files listed in order of ascending count (e.g. A count of 1 corresponds to the 0001.mp3 audio). Audio files 0001-0050 available for counted items.

## Design Notes
The first version counted items only when the control button was pressed because the button and sensor output interfered with one another. I fixed this by adding a 3-second hold requirement to reset the count to zero. I learned that mechanical buttons "bounce", which means flickering between pressed and not pressed for a few milliseconds. The code waits 25ms after detecting a press and requires the button to stay held for 3 seconds, which also prevents accidental resets.

## Limitations
- It only counts up to 50 items and any more items are ignored in the count.
- Using delay() means there are short periods where the button is not checked.

## Credits
Team Project.

- Aarushi Verma: Circuit design and wiring. Altering, testing, and debugging initial skeleton code.
- Abiola Soboyejo: Provided skeleton code. Uploaded audio files onto microSD card.
- Alex Francis: 3D printed housing for scanner.
