# Phase 1: Multimeter Design and Simulation

This phase is the theoretical design of the multimeter. Each of the four measurement functions, a voltmeter, an ammeter, an ohmmeter and a capacitance meter, is designed as a separate circuit around an Arduino, and the four circuits are combined with an LCD and two push buttons that select the measurement mode. The system is analyzed as a block diagram, the circuits are designed and simulated in Proteus, the Arduino code includes the calibration algorithms, and the enclosure is modeled in SolidWorks. The phase also includes the list of selected parts and a cost estimate.

`Arduino/Multimeter/Multimeter.ino` is the Arduino code and requires the LiquidCrystal and EmonLib libraries. `Proteus/Multimeter_Proteus.pdsprj` is the simulated circuit, and `SolidWorks/Final_Part.SLDASM` is the enclosure assembly.
