# Arduino Underground Cable Fault Locator

An Arduino-based system that detects a fault in an underground cable and displays the approximate distance of the fault from the testing end. This is the open-source documentation and code for my B.Tech project (awarded Grade A) by **Sumant Kumar**, Electrical Engineer.

## Project Overview

Underground cables are widely used in modern power distribution because they are safer and less exposed to weather than overhead lines. However, when a fault occurs underground, locating the exact fault point is difficult, time-consuming, and expensive — digging at the wrong place wastes both time and money.

This project solves that problem with a simple, low-cost approach: instead of digging along the whole cable route, the system measures the electrical resistance of the cable up to the fault point and converts that resistance into a distance, which is shown on an LCD display.

## How It Works

The working principle is **resistance-based fault detection** (based on Ohm's law):

1. A known DC voltage is applied to the cable through a resistor network that models the cable. In the prototype, series resistors represent cable sections of known length (for example, each resistor section represents 1 km of cable).
2. When a fault (such as a short circuit to ground) occurs at some point along the cable, the effective resistance of the circuit changes in proportion to the distance of the fault from the source end — because cable resistance is directly proportional to cable length.
3. The Arduino reads the voltage at a sensing point through an analog input pin. From this voltage, it calculates the resistance up to the fault point.
4. Using the known resistance per unit length of the cable, the Arduino computes the fault distance:

   `Fault distance = Resistance up to fault point / Resistance per km of cable`

5. The calculated distance (in km) is displayed on a 16x2 LCD, so maintenance staff know exactly where to dig.

Switches in the prototype are used to simulate faults at different distances along the cable for testing and demonstration.

## Components Used

| Component | Purpose |
|---|---|
| Arduino Uno | Main controller — reads voltage, calculates fault distance, drives the LCD |
| 16x2 LCD display | Shows fault status and distance |
| Resistors (series network) | Model the resistance of cable sections |
| Switches / push buttons | Simulate faults at different points on the cable |
| Potentiometer | LCD contrast adjustment |
| Connecting wires & breadboard/PCB | Circuit connections |
| DC power supply (5V) | Powers the Arduino and circuit |

## Circuit Explanation

- The resistor network is connected in series to represent the underground cable, with each section representing a fixed length of cable.
- One end of the network is connected to the supply; the other end is grounded through the fault path when a fault switch is closed.
- The junction point voltage is fed to an analog pin (A0) of the Arduino through a voltage-divider arrangement.
- The LCD is connected to the Arduino digital pins (RS, E, D4-D7) in 4-bit mode.
- When no fault switch is pressed, the LCD shows "No Fault". When a fault is simulated, the Arduino samples the analog voltage, converts it to resistance, computes the distance, and displays, for example, "Fault at 3 km".

See [`fault_locator.ino`](fault_locator.ino) for the complete Arduino sketch.

## Applications

- Locating faults in underground power distribution cables
- Reducing repair time and excavation cost for utilities and facility maintenance teams
- Telephone / communication cable fault location (with suitable calibration)
- Educational demonstration of Ohm's law, voltage dividers, and embedded systems

## Future Scope

- GSM / IoT module to send fault location alerts to maintenance staff by SMS or app notification
- GPS integration to show the fault location on a map
- Support for three-phase cables and different fault types (open circuit, short circuit, earth fault)
- Higher accuracy using precision current sensing and calibration for real cable parameters
- Data logging of fault history for predictive maintenance

## About the Author

**Sumant Kumar** — Electrical Engineer working in electrical maintenance and facility operations, based in Bihar, India. Interests: power systems, Arduino-based automation, and practical tools for electrical engineers.

- GitHub: https://github.com/sumant-kumar-eee
- LinkedIn: https://www.linkedin.com/in/sumant-kumar-8698633a0/

## License

This project is open source under the [MIT License](LICENSE). Contributions, suggestions, and improvements are welcome — please open an issue or a pull request.
