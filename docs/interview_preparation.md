# Interview Preparation — Smart Dustbin Project

**1. Explain your project.**
A touchless smart dustbin using two ultrasonic sensors on an Arduino: one detects a hand approaching and opens the lid via a servo motor, the other measures how full the bin is and triggers an LED/buzzer alert past a set threshold. It demonstrates GPIO, PWM (servo), sensor interfacing, and threshold-based control logic.

**2. How does the ultrasonic sensor measure distance?**
It sends a 10µs pulse on TRIG, the sensor emits a 40kHz sound burst, and ECHO goes HIGH for the round-trip time. Distance = (duration × speed of sound) / 2, using ~0.034 cm/µs.

**3. Why use PWM for the servo instead of a normal digital pin?**
Servos need a specific pulse width (typically 1-2ms every 20ms) to set their shaft angle — that's PWM. The Servo library abstracts this so you just call `.write(angle)`.

**4. How do you calculate bin fill percentage?**
Fill Level = Bin Height − Measured Distance; Fill % = (Fill Level / Bin Height) × 100. Sensor is mounted at the top, so a smaller measured distance means more waste.

**5. What happens if the sensor gives an invalid reading?**
`pulseIn()` is given a timeout (30ms); if no echo returns, it returns 0, which the code treats as -1 (invalid) and skips updating outputs that cycle, preventing false alerts.

**6. Why two separate ultrasonic sensors instead of one?**
Different jobs, different geometry: one faces outward for hand detection near the lid opening, the other faces down into the bin for level sensing. Combining them into one sensor/angle would create unreliable readings for both tasks.

**7. How would you scale this to multiple bins across a smart city?**
Replace Arduino with ESP32 for Wi-Fi, publish fill-level data via MQTT/HTTP to a cloud dashboard, and add bin IDs so a central system tracks and routes collection trucks based on real fill data.

**8. What are the limitations of ultrasonic sensors here?**
Sensitive to soft/absorbent materials (cloth, paper) that scatter sound waves, temperature-dependent speed of sound, and a minimum detectable distance (~2cm) causing blind spots.

**9. How did you avoid false triggering of the lid?**
A fixed distance threshold (15cm) combined with a debounce-like open/close cycle — the lid completes its full open-hold-close sequence before re-evaluating, avoiding rapid re-triggering.

**10. What would you improve given more time?**
Add a PIR sensor to distinguish humans from static objects, use a moving-average filter on distance readings to reduce noise, and add battery/solar power management for outdoor deployment.
