# System requirements

## Hardware and timing
- Two Arduino Uno controllers at 16 MHz; master reads A0 potentiometer and direction/enable switch, displays SP, PV and duty on LM016L LCD.
- A4 SDA and A5 SCL on both boards; 4.7 kΩ pull-up per line to 5 V; common ground.
- Slave address 0x08; L298 driver, PWM D9, direction D7/D8; 12 V motor; four flyback diodes.
- Quadrature encoder A/B on D2/D3, nominal 100 PPR (document actual model setting).
- I2C debugger, oscilloscope on PWM and encoder channels, two virtual terminals at 9600 baud.
- Master command and status exchange every 100 ms; slave samples and controls every 50 ms; valid-command watchdog 500 ms.

## Protocol
All frames exactly five bytes; signed 16-bit RPM high byte first; byte 4 XOR of bytes 0–3.
Command: 0x01, SP_HI, SP_LO, FLAGS (bit 0 enable, bit 1 reset integrator, remaining bits zero), checksum.
Status: STATUS (bit 0 running, bit 1 watchdog fault, bit 2 saturated), PV_HI, PV_LO, DUTY (0–255), checksum.
Clamp setpoint to ±250 RPM. Reject invalid length/checksum without refreshing watchdog. Stop motor on timeout. Keep Wire callbacks short; control math in loop.

## Measurement and control
- Interrupt-based quadrature decoding with direction; atomic count reads; compute RPM = 60 × delta counts / (decoding factor × PPR × sample seconds).
- Calculate x1/x2/x4 resolution and justify selection; compare model and measured speed at three PWM duties.
- Record open-loop speed at five duties; discuss linearity and dead band.
- Implement P then PI or PID; limit PWM and add integrator anti-windup.
- For 0 → 150 RPM, overshoot ≤10%, settling time within ±5% ≤1 s, steady-state error ≤3 RPM. Record every gain trial and final response.
- Track 150 → 80 → −100 → 0 RPM; repeat 150 RPM step with load increased 50%; compare plots and explain integral action.

## Evidence and release
Label schematic nets SDA, SCL, PWM, DIR, ENC_A, ENC_B. Capture decoded I2C write/read, watchdog stop on master pause, encoder scope and speed checks. Use simulation time, not wall time. Report includes introduction, system design/pin mapping, communication, speed measurement, controller design/tuning, results, discussion and full source appendices. PDF ≤12 pages excluding appendices; demo ≤3 minutes showing setpoint change, LCD and debugger. Deliver working Proteus project, both commented sketches and their HEX binaries, report and video in the prescribed LMS ZIP naming format. Use only Arduino core and Wire for firmware; implement encoder and PI manually. Acknowledge AI assistance and verify individual-work compliance.
