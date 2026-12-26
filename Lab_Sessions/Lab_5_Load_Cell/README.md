# Lab 5: Load Cell

Weight is measured with a strain gauge bar load cell and an HX711 24-bit amplifier. The sensor is calibrated linearly from a tare reading and a reading with a known 100 g mass, and the calibration equation is used in the Arduino code to display the mass. The code is in `Arduino/Load_Cell_Weight` and requires the Q2HX711 library, `Data/` holds the raw HX711 calibration readings, and `Images/` has a diagram of the circuit.
