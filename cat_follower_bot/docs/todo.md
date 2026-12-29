# Todo

Once it drives from the laptop, there are two things to tune on the floor:

1. Speed: `MAX_WHEEL_SPEED` and `MIN_PWM` in `diff_controller.h`, then flash again.
2. Turning: `wheel_separation_multiplier` in `controllers.yaml`, currently 1.5. If the robot turns less than you commanded, raise it. If it turns too far, lower it.
