# Hardware

## Components

| Component | Details |
| --- | --- |
| Chassis | 4WD robot car kit, two plates. The most common kit of this type, exact model name unknown |
| Motors | 4x yellow gear motors from the kit, no encoders |
| Wheels | 4x yellow 65 mm robot wheels |
| Motor driver | L298N, one channel per side with two motors in parallel |
| Microcontroller | Arduino Uno |
| Computer | Raspberry Pi 5 8GB (not bought yet, a laptop is used until then) |
| Camera | USB camera (not mounted yet) |
| Motor battery | 2x 18650 li-ion in series, through a switch |
| Raspberry Pi power | Power bank |

## Dimensions

| Dimension | Value | Source |
| --- | --- | --- |
| Length | 26 cm | measured |
| Width over the wheels | 16 cm | measured |
| Wheel diameter | 65 mm | wheel spec |
| Wheel width | 2.5 cm | kit specs |
| Front to rear, between axles | 11 cm | measured |
| Left to right, between tyre centres | 13.5 cm | width minus one wheel width |

These are set in `description/robot_core.xacro`. The wheel radius and the left to right distance are also in `config/controllers.yaml`, keep them the same.

The front of the robot is the driver and battery end.

## Wiring

Remove the ENA and ENB jumpers on the L298N first.

| L298N | Arduino | Side |
| --- | --- | --- |
| ENA | D5 | left (OUT1, OUT2) |
| IN1 | D7 | left |
| IN2 | D8 | left |
| ENB | D6 | right (OUT3, OUT4) |
| IN3 | D9 | right |
| IN4 | D10 | right |

- Battery + to the L298N 12V terminal
- Battery - to the L298N GND, and the L298N GND to the Arduino GND
- The Arduino is powered over USB. Do not connect the L298N 5V pin to it.
- The Arduino talks to the computer over the same USB cable, at 115200 baud

## Battery safety

There is no fuse and no protection board. Stop at about 6.6 V for the pair.
