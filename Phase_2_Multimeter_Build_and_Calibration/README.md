# Phase 2: Multimeter Build and Calibration

This phase builds the multimeter designed in Phase 1 and documents the changes between the simulated and the real circuit. A mini breadboard replaces the large one, a potentiometer adjusts the LCD contrast, and a low-pass filter with a corner frequency of 1000 Hz is added to each measurement circuit to remove noise. Calibration is then applied from measured data, using curve fitting in MATLAB for the ohmmeter and voltmeter and offset correction for the other two, and the enclosure is redesigned in SolidWorks for the smaller layout.

`Arduino/Multimeter/Multimeter.ino` is the final code with the calibration applied, and `SolidWorks/Box.SLDPRT` and `SolidWorks/Box_Door.SLDPRT` are the enclosure and its door.
