# Lab 3: Thermistor

The coefficients R0 and β of an NTC thermistor model, R = R0·exp(β(1/T − 1/T0)), are found by curve fitting its resistance-temperature data in MATLAB. A voltage divider followed by a non-inverting LM358 amplifier with a gain of 2 measures the resistance with an Arduino, which converts it to temperature with the fitted model.

The fit is in `MATLAB/`, the code in `Arduino/Thermistor_Temperature`, the circuit model in `Fritzing/`, and a diagram of the circuit in `Images/`.
