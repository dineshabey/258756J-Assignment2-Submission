# Distributed Embedded Velocity Control System

**IT6512 – Embedded Robotics | MSc in Artificial Intelligence, University of Moratuwa**

A Proteus-based distributed DC motor velocity controller using two Arduino Uno boards, bidirectional I2C communication, quadrature encoder feedback and closed-loop PI control.

## Demo and documentation

- [Watch/download the recorded demonstration (MP4, Git LFS)](demo_video/demo_video_.mp4)
- [Final technical report (PDF)](Documentation/IT6512_Velocity_Controller_Report_V2.pdf)
- [Editable report (Word)](Documentation/IT6512_Velocity_Controller_Report_V2.docx)
- [Experimental evidence and graph reproduction](Experimental_Evidence/README.md)
- [Final Proteus project](01_Proteus/I2C_Velocity_Controller_Integration.pdsprj)

The video is approximately 121 MiB. If GitHub displays only an LFS pointer, clone the repository with Git LFS and run `git lfs pull`.

## System architecture

```mermaid
flowchart LR
 I[Potentiometer and direction switch] --> M[Master Arduino]
 M <-->|I2C SDA/SCL| S[Slave Arduino]
 S -->|PWM and direction| D[L298 driver]
 D --> V[DC motor]
 V -->|Quadrature encoder| S
 M --> L[LCD]
```

![Final schematic](Experimental_Evidence/Screenshots/Final_System_Schematic.png)

## Implementation

| Feature | Implementation |
|---|---|
| Master | A0 potentiometer, D2 direction input, 16x2 LCD |
| Communication | GPIO open-drain software I2C master; Wire slave at 0x08; A4/A5 and 4.7 kΩ pull-ups |
| Packet format | Five bytes, signed RPM, flags/status and XOR checksum |
| Slave | Interrupt-based x4 quadrature decoding, 400 counts/revolution |
| Control | PI, Kp = 0.75, Ki = 4.0; 50 ms sample period; conditional integration |
| Protection | PWM saturation, 500 ms valid-command watchdog, flyback diodes |
| Monitoring | LCD, I2C debugger, digital oscilloscope and 9600 baud serial logs |

The software I2C master is a Proteus compatibility solution; it is not a verified 100 kHz hardware Wire master. See the report for requirement deviations and measured performance.

## Experimental results

![Bidirectional tracking](Experimental_Evidence/Performance_Graphs/tracking.png)

The recorded PI experiment tracks positive and negative commands, including +150, +80 and -100 RPM, and returns toward zero when stopped. High speed commands can exceed the simulated motor capability. See the report for settling time, overshoot, steady-state error and limitations rather than assuming all targets were met.

- [Step response](Experimental_Evidence/Performance_Graphs/step.png)
- [P versus PI / load comparison](Experimental_Evidence/Performance_Graphs/compare.png)
- [Load comparison](Experimental_Evidence/Performance_Graphs/load.png)
- [Watchdog fault test](Experimental_Evidence/Performance_Graphs/fault.png)
- [Open-loop response](Experimental_Evidence/Performance_Graphs/open.png)

## Repository navigation

| Folder | Purpose |
|---|---|
| [01_Proteus](01_Proteus/README.md) | Final simulation, diagnostic projects and original run logs |
| [02_Arduino](02_Arduino/README.md) | Production and experimental firmware |
| [Documentation](Documentation/README.md) | Final Word/PDF report |
| [Experimental_Evidence](Experimental_Evidence/README.md) | Raw logs, screenshots, Python analysis and graphs |
| [demo_video](demo_video/README.md) | Recorded demonstration (Git LFS) |
| [docs](docs/README.md) | Architecture and design references |

## Key file locations

All paths below are relative to the repository root. Click a path to open it on GitHub, or use the same path in your local project folder.

| Deliverable | Repository-relative path |
|---|---|
| Demo video | [`demo_video/demo_video_.mp4`](demo_video/demo_video_.mp4) |
| Final report (PDF) | [`Documentation/IT6512_Velocity_Controller_Report_V2.pdf`](Documentation/IT6512_Velocity_Controller_Report_V2.pdf) |
| Editable report (Word) | [`Documentation/IT6512_Velocity_Controller_Report_V2.docx`](Documentation/IT6512_Velocity_Controller_Report_V2.docx) |
| Final Proteus simulation | [`01_Proteus/I2C_Velocity_Controller_Integration.pdsprj`](01_Proteus/I2C_Velocity_Controller_Integration.pdsprj) |
| Master firmware | [`02_Arduino/master_i2c_gpio_integration/master_i2c_gpio_integration.ino`](02_Arduino/master_i2c_gpio_integration/master_i2c_gpio_integration.ino) |
| Slave PI firmware | [`02_Arduino/slave_pi/slave_pi.ino`](02_Arduino/slave_pi/slave_pi.ino) |
| Scripted master test | [`02_Arduino/master_scripted_test/master_scripted_test.ino`](02_Arduino/master_scripted_test/master_scripted_test.ino) |
| P-only firmware | [`02_Arduino/slave_p_only/slave_p_only.ino`](02_Arduino/slave_p_only/slave_p_only.ino) |
| Second PI trial | [`02_Arduino/slave_pi_trial2/slave_pi_trial2.ino`](02_Arduino/slave_pi_trial2/slave_pi_trial2.ino) |
| Open-loop firmware | [`02_Arduino/slave_open_loop/slave_open_loop.ino`](02_Arduino/slave_open_loop/slave_open_loop.ino) |
| Final schematic | [`Experimental_Evidence/Screenshots/Final_System_Schematic.png`](Experimental_Evidence/Screenshots/Final_System_Schematic.png) |
| Raw experiment logs | [`Experimental_Evidence/Raw_Logs/`](Experimental_Evidence/Raw_Logs/) |
| Performance graphs | [`Experimental_Evidence/Performance_Graphs/`](Experimental_Evidence/Performance_Graphs/) |
| Python plotting script | [`Experimental_Evidence/Python_Analysis/plot_results.py`](Experimental_Evidence/Python_Analysis/plot_results.py) |
| Experimental evidence guide | [`Experimental_Evidence/README.md`](Experimental_Evidence/README.md) |
| Architecture notes | [`docs/architecture.md`](docs/architecture.md) |
| System requirements | [`SYSTEM_REQUIREMENTS.md`](SYSTEM_REQUIREMENTS.md) |

## Reproduce the simulation

1. Install Proteus 8 with the compatible Arduino Uno model and Arduino IDE with the AVR Uno board core.
2. Clone this private repository using an authorized GitHub account:
   ```sh
   git lfs install
   git clone https://github.com/dineshabey/Distributed-Velocity-Control-System.git
   cd Distributed-Velocity-Control-System
   git lfs pull
   ```
3. Open and compile the [master](02_Arduino/master_i2c_gpio_integration/master_i2c_gpio_integration.ino) and [PI slave](02_Arduino/slave_pi/slave_pi.ino) sketches for Arduino Uno. Export compiled binaries; select the HEX **without** bootloader.
4. Open the final integration project in Proteus. Stop simulation and set each Arduino's Upload Hex File property to its corresponding exported HEX; use local paths if necessary (16 MHz, serial 9600 baud).
5. Run the simulation, vary RV1 and SW1, and observe SP, PV, PWM and I2C status. Use the scripted master for timed tracking/fault tests instead of the manual master when reproducing those experiments.

### Regenerate graphs

```sh
python -m pip install numpy matplotlib
python Experimental_Evidence/Python_Analysis/plot_results.py
```

## Author and scope

P. D. Abeysinghe – MSc in AI, University of Moratuwa. Conventional PI control