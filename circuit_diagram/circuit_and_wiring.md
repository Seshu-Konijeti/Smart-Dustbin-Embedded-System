# Circuit Diagram & Wiring — Smart Dustbin

## Text-Based Architecture

```
   [Hand/Object] --> HC-SR04 #1 --> Arduino UNO --> Servo Motor --> Lid
                                        |
   [Waste Level] --> HC-SR04 #2 --------+--> Fill % --> LED/Buzzer Alert
```

## Component List

| Component            | Qty | Role                              |
|-----------------------|-----|------------------------------------|
| Arduino UNO / ESP32   | 1   | Main controller                   |
| HC-SR04 Ultrasonic #1 | 1   | Hand/object detection (lid)       |
| HC-SR04 Ultrasonic #2 | 1   | Bin fill-level detection          |
| SG90 Servo Motor      | 1   | Opens/closes lid                  |
| Buzzer                | 1   | Full-bin audio alert              |
| Green LED              | 1   | Normal status indicator           |
| Red LED                | 1   | Full-bin status indicator         |
| Breadboard + jumpers   | -   | Prototyping                        |
| 5V power supply / USB  | 1   | Power                              |

## Pin Mapping (Arduino UNO)

| Module               | Pin on Sensor | Arduino Pin |
|-----------------------|---------------|-------------|
| Ultrasonic #1 (hand)  | VCC           | 5V          |
|                        | GND           | GND         |
|                        | TRIG          | D2          |
|                        | ECHO          | D3          |
| Ultrasonic #2 (level) | VCC           | 5V          |
|                        | GND           | GND         |
|                        | TRIG          | D4          |
|                        | ECHO          | D5          |
| Servo Motor            | Signal        | D6          |
|                        | VCC           | 5V          |
|                        | GND           | GND         |
| Buzzer                 | +             | D7          |
|                        | -             | GND         |
| Green LED               | Anode         | D8 (via 220Ω resistor) |
|                        | Cathode       | GND         |
| Red LED                 | Anode         | D9 (via 220Ω resistor) |
|                        | Cathode       | GND         |

> Note: ECHO pins output 5V, which is safe for UNO. On ESP32 (3.3V logic),
> use a voltage divider (1kΩ + 2kΩ) on ECHO lines to avoid damaging GPIOs.

## Connection Notes

- Both ultrasonic sensors share VCC/GND rails on the breadboard — only TRIG/ECHO pins are unique.
- Mount Sensor #1 above the lid opening, facing outward/downward to catch hand approach.
- Mount Sensor #2 inside the bin lid, facing straight down into the bin for level sensing.
- Servo horn should be mechanically linked to the lid hinge (string, gear, or arm).
- Keep buzzer/LED grounds common with Arduino GND.

## Sensor Threshold Table

| Parameter                  | Value        |
|-----------------------------|--------------|
| Hand detect distance         | ≤ 15 cm      |
| Bin height (sensor to floor) | 30 cm        |
| Full-bin alert threshold     | ≥ 85% fill   |
| Lid open hold time           | 3000 ms      |
