# Vehicle Detection Based Automatic Entry and Exit Gate using IR Sensors and LPC2129

An embedded C mini project on the **LPC2129 (ARM7)** microcontroller. Two IR sensors detect a vehicle arriving and a vehicle leaving. The controller opens a servo-driven gate, shows the vehicle counts and gate status on an LCD, and gives feedback with LEDs and a buzzer. Up to *6 vehicles* are allowed inside at a time.
## Block diagram


![Block diagram](block-diagram.png)



## Flowchart


![Flowchart](flowchart.png)
## Features
- IR sensor 1 detects an **entering** vehicle, IR sensor 2 detects an **exiting** vehicle
- Servo motor gate (PWM): opens, stays open for 5 seconds, then closes
- LCD shows **IN count**, **OUT count** and **gate status**
- Red LED for gate closed, green LED for gate open
- Buzzer beeps when a vehicle is detected
- "No space available" message when 6 vehicles are already inside

## Hardware
| Component | Details |
|---|---|
| Microcontroller | LPC2129 (ARM7TDMI-S), 12 MHz crystal, PLL to 60 MHz, PCLK = 15 MHz |
| IR sensors (x2) | Active low (output goes low when a vehicle is detected) |
| Display | HD44780 compatible character LCD (LM016L in Proteus), 8-bit mode |
| Gate | Servo motor on a PWM output |
| Indicators | Red LED, green LED, buzzer |

## Pin connections
| Signal | LPC2129 pin |
|---|---|
| LCD D0 - D7 | P0.0 - P0.7 |
| LCD RS | P0.8 |
| LCD E | P0.9 |
| Red LED | P0.10 |
| Green LED | P0.11 |
| IR sensor 1 (entry) | P0.14 |
| IR sensor 2 (exit) | P0.15 |
| Buzzer | P0.17 |
| Servo signal | P0.21 (PWM5) |

LCD RW goes to ground. Power the servo from its own 5 V supply and join its ground to the controller ground.

## How it works
1. At power on the LCD shows the project title.
2. **Entry:** when IR sensor 1 goes low and fewer than 6 vehicles are inside, the buzzer beeps, the gate opens, the IN count increases and the LCD shows the gate as open. After 5 seconds the gate closes.
3. **Full:** if 6 vehicles are inside, the LCD shows that no space is available and the gate stays closed.
4. **Exit:** when IR sensor 2 goes low, the buzzer beeps, the OUT count increases, the IN count decreases and the gate opens and closes the same way.

The servo uses a 50 Hz PWM signal (20 ms period). A 1 ms pulse is the closed position and a 2 ms pulse is the open position.

## Project files
| File | Purpose |
|---|---|
| main.c | Main program and gate logic |
| lcdheader.h | LCD driver (init, command, data, string) |
| delay.h | Timer0 and software delay functions |
| servomotor.h | PWM setup, gate open and close |
| led.h | Red and green LED functions |
| buzzer.h | Buzzer function |
| Startup.s | ARM7 startup code and clock (PLL) setup |
| vehicle_gate.uvproj | Keil uVision project file |
| vehicle_gate.hex | Ready to load hex file (for Proteus or a programmer) |

## Build and run
### Keil uVision
1. Open vehicle_gate.uvproj (device: NXP LPC2129).
2. Make sure Create HEX File is ticked under Options for Target, Output.
3. Build the target. This produces vehicle_gate.hex.

### Proteus simulation
1. Place the LPC2129 (or LPC2124), LM016L LCD, two push buttons with 10k pull-ups (to stand in for the IR sensors), LEDs with 330 ohm resistors, a buzzer and a servo motor.
2. Wire them using the pin table above.
3. Double-click the microcontroller, set the crystal frequency to 12 MHz and set the program file to vehicle_gate.hex.
4. Run the simulation and press the buttons to simulate vehicles.

## Tools
- Keil uVision4 (ARM compiler)
- Proteus (simulation)
- Flash magic(upload hex file)

## Author

**Surendiran R**  
B.E. Electronics and Communication Engineering
