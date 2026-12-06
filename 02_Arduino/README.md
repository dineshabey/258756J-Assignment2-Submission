# Arduino firmware

## Final simulation pair

- [Master GPIO I2C integration](master_i2c_gpio_integration/master_i2c_gpio_integration.ino): operator input, LCD, command/status exchange.
- [PI slave](slave_pi/slave_pi.ino): quadrature speed feedback, PWM, direction, PI and watchdog; Kp 0.75, Ki 4.0.

## Test variants

- [Scripted master](master_scripted_test/master_scripted_test.ino): timed step, direction and fault tests.
- [P-only](slave_p_only/slave_p_only.ino), [second PI trial](slave_pi_trial2/slave_pi_trial2.ino), [open loop](slave_open_loop/slave_open_loop.ino): comparison experiments.
- Remaining sketches are staged LCD, input, communication or environment diagnostics, not the final firmware pair.

Compile each sketch separately in Arduino IDE for Uno, then export the non-bootloader HEX. Generated build directories may be ignored; regenerate them locally. Do not move or rename sketch directories unnecessarily.

[Back to main README](../README.md)
