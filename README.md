# Cat Follower Robot

A 4WD robot that follows my cat around to keep him active.

# Environment Setup

## Dev Machine

### Prequisites

- Ubuntu 24
- ROS2
- python3 & pip3

### Installation Instructions

1. In `home`  directory:
    1. `mkdir cat_follower_ws` 
    2. `cd cat_follower_ws` 
    3. `mkdir src` 
    4. `cd src` 
    5. `git clone git@github.com:YaraShahin/robocup_bot.git cat_follower_bot` 
    <br> Note: You may need to configure github ssh key for authentication (if you haven’t done already)
    6. `cd ./../` 
    7. `colcon build --symlink-install` 
    8. `source install/setup.bash` 
2. Installing Dependancies:
    1. System Updates
        
        ```bash
        sudo apt update
        sudo apt upgrade
        ```
        
    2. Generic ROS dependencies
        
        ```bash
        sudo apt install ros-jazzy-ros-base python3-argcomplete
        sudo apt install ros-dev-tools
        ```
        
    3. Project-specific installations
    
        ```bash
        sudo apt install ros-jazzy-ros2-control
        sudo apt install ros-jazzy-ros2-controllers
        sudo apt install ros-jazzy-joint-state-publisher-gui
        sudo apt install ros-jazzy-xacro
        sudo apt install ros-jazzy-teleop-twist-keyboard
        sudo apt install libserial-dev
        ```

3. rebuild
  
## Raspberry pi

### Prequisites

- Ubuntu 24
- ROS2
- python3 & pip3

### Installation Instructions

1. In `home`  directory :
    1. `mkdir cat_follower_ws` 
    2. `cd cat_follower_ws` 
    3. `mkdir src` 
    4. `cd src` 
    5. `git clone git@github.com:YaraShahin/robocup_bot.git cat_follower_bot` 
    <br> Note: You may need to configure github ssh key for authentication (if you haven’t done already)
    6. `cd ./../` 
    7. `colcon build --symlink-install` 
    8. `source install/setup.bash` 
2. Installing Dependancies:
    1. System Updates
        
        ```bash
        sudo apt update
        sudo apt upgrade
        ```
        
    2. Generic ROS dependencies
        
        ```bash
        sudo apt install ros-jazzy-ros-base python3-argcomplete
        sudo apt install ros-dev-tools
        ```
        
    3. Project-specific installations
    
        ```bash
        sudo apt install ros-jazzy-ros2-control
        sudo apt install ros-jazzy-ros2-controllers
        sudo apt install ros-jazzy-xacro
        sudo apt install libserial-dev
        sudo apt install python3-serial
        ```
    
    4. Opening Access to USB port for Arduino Communication
        ```bash
        sudo chmod a+rw /dev/ttyACM0
        ```

3. rebuild


## Arduino Uno

Using arduino-ide:

1. Open the directory: `/cat_follower_bot/firmware/ROSArduinoBridge/`
2. Flash `ROSArduinoBridge.ino` . Make sure that all the dependent `.ino`  and `.h`  files are also flashed.

To communicate to Uno from pi:
1. Enable port: `sudo chmod a+rw /dev/ttyACM0`
2. `pyserial-miniterm -e /dev/ttyACM0 115200`

## Real Robot

IN ORDER:
1. Put the robot on a stand so the wheels are off the ground the first time any new motor code runs.
2. Turn on the battery switch to power up the motors (2x 18650 li-ion). Stop at about 6.6 V for the pair, there is no protection board.
3. using USB-C cable, connect power from the power bank to Raspberry pi.
4. Connect the arduino to the Raspberry pi (or the laptop) with the USB cable, this also powers it up.
5. ssh into the pi
6. launch_robot: `ros2 launch cat_follower_bot launch_robot.launch.py`

# Project Structure

- `cat_follower_bot`: urdf, configs and launch files
- `diffdrive_arduino`: ros2_control hardware interface that talks to the arduino, from https://github.com/joshnewans/diffdrive_arduino (humble branch, unmodified)
- `firmware`
    - `ROSArduinoBridge`: flashed to the arduino, for motor control
    - `motor_test`: standalone wiring test, already tested on the robot
    - `test`: checks `ROSArduinoBridge` on the PC without a board

# Useful Commands

- If you have multiple ROS versions: `source /opt/ros/jazzy/setup.bash`
- In each new terminal or after build, source your ws: `source install/setup.bash`
- After the addition of any new file in your ws: `colcon build --symlink-install`
- To capture current transformation tree: `ros2 run tf2_tools view_frames` 
Note: for any dynamic joints, a joint_state_publisher must be running for tf to see them.
- For system debugging:
    - Event logs: `journalctl -fe`
    - To see if pi is undervoltaged: `vcgencmd get_throttled` where 0x0 means good.
- To ssh into raspberry pi:
    1. run `ifconfig`  to get your own ip-address
    2. `sudo apt-get install nmap` 
    3. `nmap -sP 192.168.85.*`  to scan ip-address like yours on the same network
    4. try them one by one (excpet yours) till you get the pi
    5. `ssh pi@<pi-ip-address>` 
- System updates
    
    ```bash
    sudo apt update
    sudo apt upgrade
    ```
    
- To enable a serial port (such as when connecting to arduino): `sudo chmod a+rw /dev/ttyACM0`
- To get command history: `history`

# Common Troubleshooting

- If there’s any command not working, try it with `sudo`  access.
- Boost_INCLUDE_DIR missing Error:
    - check if libboost exists using grep
    - if not, install and re-build