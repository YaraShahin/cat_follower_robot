## Main Robot Package 

This is the main package, responsible for robot motion, down to direct low-level control of motors. It contains config files for urdf, other HW descriptions, and real robot launch files. 

### Package Structure
- `config`
    - rviz environment configs
    - `controllers.yaml` for ros2_control controllers
- `description`: urdf files
    - `robot.urdf.xacro`: main urdf file that includes the rest of the description files.
    - `robot_core.xacro`: hardware description of the robot chassis, wheels and camera.
    - `ros2_control`: robot motor contorl hardware plugin (real robot or mock)
    - `inertial_macros.xacro`: for the inertia of the links
- `docs`
    - `hardware.md`: components, dimensions and wiring
    - `todo.md`
- `launch`
    - `launch_robot.launch.py`: launches rsp for robot_description, controller_manager of ros2_control, diff_drive_controller of ros2_control, joint_state_broadcaster of ros2_control, and rviz.
    - `rsp.launch.py`: xacro parses urdf which robot_state_publisher uses to publish robot_description.


## Interfaces of `launch_robot.launch.py`
- Send TwistStamped commands on:
    - `/cmd_vel` 
- monitor sensors:
    - `/odom`
- robot model info:
    - `/dynamic_joint_states`
    - `/joint_states`
    - `/tf`
    - `/robot_description`
    - `/tf_static`'

## Commands for real robot bringup

1. launch_robot: `ros2 launch cat_follower_bot launch_robot.launch.py` <br>
Without the robot: `ros2 launch cat_follower_bot launch_robot.launch.py use_mock_hardware:=true` <br>
Without rviz (on the pi over ssh): `ros2 launch cat_follower_bot launch_robot.launch.py headless:=true`
2. if launched with `headless:=true`, open rviz2 on dev machine with the complete environment: `rviz2 -d <ws-path>/src/cat_follower_bot/cat_follower_bot/config/drive_bot.rviz`
3. send motor velocity commands in TwistStamped msgs on `/cmd_vel` topic <br>
Example using teleop: `ros2 run teleop_twist_keyboard teleop_twist_keyboard --ros-args -p stamped:=true`









