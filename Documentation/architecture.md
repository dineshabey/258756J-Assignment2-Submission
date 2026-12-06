# Hardware architecture (planned)

Master: operator inputs, setpoint and LCD; I2C master sends commands and reads status.
Slave: encoder interrupts, 50 ms velocity loop, PWM/direction outputs and watchdog.
L298: interfaces logic signals with 12 V motor supply.
Motor encoder: provides feedback to slave.

Next: confirm pin mapping and schematic in Proteus. This document is a design outline, not evidence of completed integration.
