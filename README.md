# Smart Dustbin – Industry-Oriented Embedded System

Touchless smart dustbin with automatic lid control, waste-level monitoring, and
full-bin alerts, built on Arduino/ESP32 with dual ultrasonic sensors.

## Overview

A hand/object approaching the bin triggers an ultrasonic sensor, which opens
the lid via a servo motor and auto-closes it after a short delay. A second
ultrasonic sensor continuously measures how full the bin is; once it crosses
a threshold, a buzzer and red LED alert nearby staff, while a green LED
indicates normal status.

## Problem Statement

Manual dustbin lids are unhygienic (repeated hand contact) and static bins
give no visibility into fill status until they overflow. This project solves
both with sensor-driven automation and real-time fill monitoring.

## Industry Relevance

| Sector             | Value delivered                                   |
|---------------------|------------------------------------------------------|
| Smart cities         | Waste collection routing based on real fill data      |
| Hospitals            | Touchless operation reduces contamination risk         |
| Airports / malls     | Reduces overflow in high-footfall public areas         |
| Offices / campuses   | Lower manual monitoring overhead                        |
| Industrial facilities| Predictable, automated waste management                |

## Features

- Touchless, sensor-triggered lid opening
- Real-time bin fill percentage calculation
- Visual (LED) + audible (buzzer) full-bin alerts
- Modular code: lid control, bin level, and alerts can be tested independently
- Fully simulatable with zero hardware (Wokwi)

## Embedded Concepts Used

GPIO digital I/O, PWM (servo control), ultrasonic time-of-flight distance
sensing, threshold-based control logic, sensor calibration, and modular
Embedded C / Arduino programming.

## Components Used

See [`circuit_diagram/circuit_and_wiring.md`](circuit_diagram/circuit_and_wiring.md)
for the full component list and pin mapping.

- Arduino UNO (or ESP32)
- 2x HC-SR04 Ultrasonic Sensor
- SG90 Servo Motor
- Buzzer, Green LED, Red LED
- Breadboard + jumper wires

## Architecture

```
[Hand/Object] --> HC-SR04 #1 --> Arduino --> Servo Motor --> Lid
                                     |
[Waste Level] --> HC-SR04 #2 -------+--> Fill % --> LED/Buzzer Alert
```

## Folder Structure

```
Smart-Dustbin-Embedded-System/
├── arduino_code/       # Main firmware + standalone module test sketches
├── circuit_diagram/     # Wiring diagram and pin mapping
├── simulation/          # Wokwi virtual simulation guide
├── reports/              # Testing strategy and results
├── docs/                 # Interview prep, GitHub proof plan
├── screenshots/          # Proof checklist
├── src/, data/, outputs/ # Reserved for future extensions (logging, dashboards)
└── README.md
```

## Bin-Level Formula

```
Fill Level (cm)   = Bin Height − Measured Distance
Fill Percentage   = (Fill Level / Bin Height) × 100
```

Example (Bin Height = 30 cm):

| Measured Distance | Fill Level | Fill % |
|---------------------|--------------|--------|
| 30 cm                | 0 cm          | 0% (empty) |
| 22.5 cm               | 7.5 cm        | 25% |
| 15 cm                 | 15 cm         | 50% |
| 7.5 cm                 | 22.5 cm       | 75% |
| 3 cm                   | 27 cm         | 90% |
| 0 cm                   | 30 cm         | 100% (full) |

## Installation (Real Hardware)

1. Install [Arduino IDE](https://www.arduino.cc/en/software).
2. Install the `Servo` library (usually bundled by default).
3. Connect hardware per the wiring table.
4. Select Board (Arduino UNO) and correct COM Port.
5. Upload `arduino_code/smart_dustbin_main.ino`.
6. Open Serial Monitor (9600 baud) to view live status.

## Running the Virtual Simulation

No hardware required — see
[`simulation/wokwi_simulation_guide.md`](simulation/wokwi_simulation_guide.md)
for full step-by-step instructions using Wokwi.

## Testing

See [`reports/testing_strategy.md`](reports/testing_strategy.md) for the full
test case table (13 cases covering lid, fill levels, alerts, and edge cases).

## Screenshots / Proof

See [`screenshots/CHECKLIST.md`](screenshots/CHECKLIST.md).

## Future Improvements

- Add ESP32 + Wi-Fi to push fill data to a cloud dashboard
- Multi-bin monitoring for smart-city deployment
- PIR sensor to distinguish humans from static objects
- Moving-average filter on ultrasonic readings for noise reduction

## Learning Outcomes

Sensor interfacing, PWM/servo control, threshold-based embedded logic,
modular firmware design, and hardware-free validation via simulation.

## Interview Prep

See [`docs/interview_preparation.md`](docs/interview_preparation.md).

## Author

Seshu — B.Tech ECE, SRKR Engineering College
