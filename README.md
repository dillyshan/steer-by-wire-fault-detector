# Self-Diagnosing Steer-by-Wire Rig

An Arduino-based steering rig that compares the commanded steering angle with the measured wheel angle, with the goal of detecting and identifying steering faults.

**Status: in progress.** The Testing and Verification table shows what works so far.

## Project Overview

A joystick commands a steering angle, an **SG90 servo** turns the wheel through a linkage, and a **potentiometer** at the wheel measures where it actually went. Comparing the two shows when the steering did not follow the command. Servo current sensing is planned so the rig can also tell a jam from a disconnected linkage.

## Planned Features

- Joystick-controlled steering limited to ±30°
- Independent wheel-angle measurement
- Fault detection for a jam, a disconnected linkage and a failed angle sensor
- Safe shutdown and LCD fault message
- Servo current sensing with an LM741 op-amp
- Custom task scheduler with measured timing
- Python logger and live plot

## Hardware Components

| Component | Purpose |
|---|---|
| Arduino Uno R3 | Main microcontroller |
| SG90 servo | Steering actuator |
| Thumbwheel potentiometer | Wheel-angle measurement |
| Joystick module | Steering input |
| 4×AA rechargeable battery pack | Separate servo supply |
| Breadboard and jumper wires | Circuit assembly |

## Hardware Connections

| Component / terminal | Connection |
|---|---|
| Potentiometer outer pins | **5V** and **GND** |
| Potentiometer middle pin | **A0** |
| Joystick VRx | **A1** |
| Joystick +5V / GND | **5V** / **GND** |
| Servo signal (orange) | **D9** |
| Servo power (red) | Battery pack positive |
| Servo ground (brown) | Battery pack negative |
| Battery pack negative | Arduino **GND** |

**Hardware note:** The battery pack positive must not be connected to the Arduino 5V pin. Only the grounds are shared.

**Test setup:** The first joystick test was run with the servo unloaded and powered from the Arduino 5V supply. The separate servo supply will be added before any load or jam testing.

## Testing and Verification

| Test | Expected result | Outcome |
|---|---|---|
| Angle potentiometer, full turn | Reads about 0 to 1023 | Passed (0 to 1023) |
| Joystick steering | Servo follows the joystick within ±30° | Passed (full range, returns to 0°) |
| Measured wheel angle | Reading follows the servo through the linkage | Not yet tested |

## Repository Structure

```text
steer-by-wire-fault-detector/
├── README.md
└── firmware/
    ├── angle_sensor_test/
    │   └── angle_sensor_test.ino
    └── steering_test/
        └── steering_test.ino
```
