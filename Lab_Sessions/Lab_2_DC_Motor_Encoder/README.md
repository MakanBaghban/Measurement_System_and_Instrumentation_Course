# Lab 2: DC Motor and Encoder

A DC motor is driven with an L298N motor driver and its speed is measured with an incremental encoder. The encoder pulses are counted with an external interrupt, and a timer interrupt converts the count into a speed in revolutions per minute, which is printed to the serial monitor. The code in `Arduino/Motor_Speed_Encoder` requires the TimerOne library.
