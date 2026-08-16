# Virtual Simulation Guide — Wokwi

No hardware? Simulate the entire project at https://wokwi.com (free, browser-based).

## Steps

1. Go to wokwi.com -> New Project -> Arduino Uno.
2. Delete the default sketch and paste `arduino_code/smart_dustbin_main.ino`.
3. Add components from the parts panel:
   - 2x "HC-SR04 Ultrasonic Distance Sensor"
   - 1x "Servo Motor (SG90)"
   - 1x "Buzzer"
   - 2x "LED" (set colors to green and red)
4. Wire each part to match `circuit_diagram/circuit_and_wiring.md` pin table
   (click and drag wires between pins in the Wokwi diagram editor).
5. Click the green "Play" button to start simulation.
6. In Sensor #1's properties panel, drag the "distance" slider below 15 cm
   to simulate a hand approaching -> confirm the servo horn rotates (lid opens)
   and returns to 0° after ~3 seconds.
7. In Sensor #2's properties panel, set distance to simulate fill levels:
   - dist = 30 cm -> 0% (empty)
   - dist = 22.5 cm -> 25%
   - dist = 15 cm -> 50%
   - dist = 7.5 cm -> 75%
   - dist = 4.5 cm -> 85% (alert threshold)
   - dist = 0 cm -> 100% (full)
8. Confirm Red LED + buzzer trigger at ≥85%, Green LED stays on below that.
9. Open the Serial Monitor (bottom panel) to watch live distance/fill logs.

## Expected Serial Monitor Output

```
Smart Dustbin System Initialized
Bin Fill: 0 %
Hand detected at 10 cm -> Opening lid
Lid closed
Bin Fill: 50 %
Bin Fill: 87 %
ALERT: Bin nearly full!
```

## Screenshots to Capture for GitHub Proof

- Full Wokwi circuit diagram (all parts wired)
- Lid closed state (servo at 0°)
- Lid open state (servo at 90°, sensor 1 slider < 15cm)
- Bin at 0%, 50%, and ≥85% fill states
- Serial Monitor showing the alert message
