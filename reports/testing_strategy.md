# Testing Strategy — Smart Dustbin

| # | Test Case                         | Input Condition            | Expected Output                        | Pass/Fail |
|---|------------------------------------|------------------------------|------------------------------------------|-----------|
| 1 | No object near dustbin              | Sensor1 dist > 15cm          | Lid stays closed                          |           |
| 2 | Hand approaches                     | Sensor1 dist ≤ 15cm          | Lid opens (servo -> 90°)                  |           |
| 3 | Lid auto-close                      | 3s after opening              | Servo returns to 0°                       |           |
| 4 | Empty bin                           | Sensor2 dist = 30cm          | Fill = 0%, Green LED ON                   |           |
| 5 | Half-full bin                       | Sensor2 dist = 15cm          | Fill = 50%, Green LED ON                  |           |
| 6 | 75% full bin                        | Sensor2 dist = 7.5cm         | Fill = 75%, Green LED ON                  |           |
| 7 | 90% full bin                        | Sensor2 dist = 3cm           | Fill = 90%, Red LED + Buzzer ON           |           |
| 8 | Full bin                            | Sensor2 dist = 0cm           | Fill = 100%, Red LED + Buzzer ON          |           |
| 9 | Red LED activation                  | Fill ≥ 85%                    | Red LED HIGH, Green LED LOW               |           |
| 10| Buzzer activation                   | Fill ≥ 85%                    | Buzzer pulses ON for 200ms                |           |
| 11| Sensor invalid reading (no echo)    | Echo pulse timeout             | Serial prints "invalid reading", no crash |           |
| 12| Servo not responding                | Disconnect servo signal wire   | No lid movement, rest of system unaffected|           |
| 13| Rapid repeated hand detection       | Hand waved multiple times fast | Each detection re-triggers open/close cycle without hang |           |

## Calibration Notes

- Test in a fixed lighting/temperature environment; ultrasonic readings can drift with temperature.
- Re-measure `BIN_HEIGHT_CM` physically for your actual bin before deployment.
- Adjust `FULL_BIN_THRESHOLD_PERCENT` based on how early you want the alert to fire.
