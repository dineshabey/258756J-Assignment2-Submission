# Distributed Embedded Velocity Control System

**IT6512 – Embedded Robotics | MSc in Artificial Intelligence, University of Moratuwa**

A Proteus-based distributed DC motor velocity controller using two Arduino Uno boards, bidirectional I2C communication, quadrature encoder feedback and closed-loop PI control.

## Run the simulation in Proteus

> [!IMPORTANT]
> **START HERE — open the existing Proteus project first.** If Proteus is installed, go directly to Step 1. No circuit redesign is required. [Open the project file](01_Proteus/I2C_Velocity_Controller_Integration.pdsprj).

### 1. Download/extract the submission and install the compatible Proteus software if not already installed (see Step 2).
2. Open the existing Proteus project

1. Open the `01_Proteus` folder in File Explorer.
3. Double-click [I2C_Velocity_Controller_Integration.pdsprj](01_Proteus/I2C_Velocity_Controller_Integration.pdsprj).
4. Open the **Schematic Capture** tab and ensure simulation is stopped.

### 2. Install and prepare the software

- Install Proteus 8 Professional with Arduino simulation support.
- Install the compatible Arduino UNO V4 model used by this project (The Engineering Projects); if the model is missing, install its compatible library/model using the provider's instructions.
- Install Arduino IDE with Arduino AVR Boards support (Arduino Uno) only if a HEX file needs to be generated.
- Download and extract the submission locally, or clone it using Git LFS:

```sh
git lfs install
git clone https://github.com/dineshabey/258756J-Assignment2-Submission.git
cd 258756J-Assignment2-Submission
git lfs pull
```

### 3. Prepare the firmware HEX files

The [Master HEX](02_Arduino/master_i2c_gpio_integration/master_i2c_gpio_integration.ino.hex) is included. The Slave HEX was not found at its expected location when checked; export it from the Slave sketch if it is missing from your copy. Use the included matching non-bootloader HEX files whenever available.

1. If the Master HEX needs rebuilding, open [master_i2c_gpio_integration.ino](02_Arduino/master_i2c_gpio_integration/master_i2c_gpio_integration.ino) in Arduino IDE.
2. Select **Tools → Board → Arduino AVR Boards → Arduino Uno**.
3. Select **Sketch → Export Compiled Binary**. Locate the generated `master_i2c_gpio_integration.ino.hex` in the sketch's build directory.
4. Repeat for [slave_pi.ino](02_Arduino/slave_pi/slave_pi.ino), producing `slave_pi.ino.hex`.
5. Use the HEX file **without** `with_bootloader` in its name. If the extracted submission already contains the matching HEX files, use those instead.

### 4. Load Master and Slave firmware

| Board | Source folder | Program file to select |
|---|---|---|
| MASTER (ARD1) | `02_Arduino/master_i2c_gpio_integration/` | `master_i2c_gpio_integration.ino.hex` |
| SLAVE (ARD2) | `02_Arduino/slave_pi/` | `slave_pi.ino.hex` |

For each board:

1. Double-click the Arduino UNO component in the schematic (or right-click → Edit Properties).
2. Locate **Upload Hex File** (called **Program File** on some models).
3. Click the folder/browse icon and select the corresponding HEX included or generated in Step 3. Do not select the `.ino` source or the other board's HEX.
4. Set **Clock Frequency = 16 MHz**. For the UNO V4 monitor, set **Built-in serial monitor = YES**, **Monitor baud rate = 9600**, and **Open the monitor window at Run = YES**, if these properties are available.
5. Click **OK**. Repeat for the other board and save the project. No wiring changes are needed.

### 5. Start and verify

1. Click the **Run/Play** button in Proteus.
2. Set RV1 to 20% for approximately 50 RPM; use SW1 to choose the direction.
3. Increase RV1 to 60% for a 150 RPM setpoint and allow the motor to settle.
4. Check LCD SP (setpoint), PV (measured velocity), D (PWM command 0–255), and I2C:OK.
5. Test reverse direction (for example 40% RV1 gives approximately -100 RPM in reverse). Set RV1 to zero to stop.
6. If instrument windows are hidden, minimize the serial monitor windows and select the Digital Oscilloscope and I2C Debugger from Proteus's Debug menu while running, where available.

For timed tracking/watchdog experiments, compile the [scripted master](02_Arduino/master_scripted_test/master_scripted_test.ino) instead of the manual master; keep the PI slave. Restore the manual master HEX for ordinary RV1/SW1 operation.

### Troubleshooting

- Missing HEX: re-export for Arduino Uno and browse to the actual local file.
- Missing UNO model: install the compatible UNO V4 simulation model.
- LCD shows a fixed setpoint: confirm the manual Master HEX is loaded, not the scripted test.
- Motor does not respond: check both firmware selections, I2C status, and serial monitor output. Preserve the supplied wiring.
- Demo video is a small text file: run `git lfs pull` in a Git clone.

## Demo and documentation

- [Watch/download the recorded demonstration (MP4, Git LFS)](demo_video/demo_video_.mp4)
- [Final technical report (PDF)](Documentation/258756J_Velocity_Controller_Report_V2.pdf)
- [All tested screenshots (PDF)](Documentation/all_tested_screenshots.pdf)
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
| [01_Proteus](01_Proteus/) | Final integration simulation |
| [02_Arduino](02_Arduino/README.md) | Production and experimental firmware |
| [Documentation](Documentation/README.md) | Final PDF report and screenshots |
| [Experimental_Evidence](Experimental_Evidence/README.md) | Raw logs, screenshots, Python analysis and graphs |
| [demo_video](demo_video/README.md) | Recorded demonstration (Git LFS) |

## Key file locations

All paths below are relative to the repository root. Click a path to open it on GitHub, or use the same path in your local project folder.

| Deliverable | Repository-relative path |
|---|---|
| Demo video | [`demo_video/demo_video_.mp4`](demo_video/demo_video_.mp4) |
| Screenshot evidence PDF | [`Documentation/all_tested_screenshots.pdf`](Documentation/all_tested_screenshots.pdf) |
| Final report (PDF) | [`Documentation/258756J_Velocity_Controller_Report_V2.pdf`](Documentation/258756J_Velocity_Controller_Report_V2.pdf) |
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
| Architecture notes | [`Documentation/architecture.md`](Documentation/architecture.md) |
| System requirements | [`SYSTEM_REQUIREMENTS.md`](SYSTEM_REQUIREMENTS.md) |

### Regenerate graphs

```sh
python -m pip install numpy matplotlib
python Experimental_Evidence/Python_Analysis/plot_results.py
```

## Author and scope

P. D. Abeysinghe – MSc in AI, University of Moratuwa. Conventional PI control