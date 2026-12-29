import os

from ament_index_python.packages import get_package_share_directory

from launch import LaunchDescription
from launch.substitutions import LaunchConfiguration, Command
from launch.actions import DeclareLaunchArgument
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue


def generate_launch_description():

    use_mock_hardware = LaunchConfiguration('use_mock_hardware')
    serial_port = LaunchConfiguration('serial_port')

    # Process the URDF file
    pkg_path = os.path.join(get_package_share_directory('cat_follower_bot'))
    xacro_file = os.path.join(pkg_path,'description','robot.urdf.xacro')
    robot_description_config = Command(['xacro ', xacro_file, ' use_mock_hardware:=', use_mock_hardware, ' serial_port:=', serial_port])
    
    # Create a robot_state_publisher node
    params = {'robot_description': ParameterValue(robot_description_config, value_type=str)}
    node_robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        output='screen',
        parameters=[params]
    )


    # Launch!
    return LaunchDescription([
        DeclareLaunchArgument(
            'use_mock_hardware',
            default_value='false',
            description='Simulate the motors if true, no Arduino needed'),
        DeclareLaunchArgument(
            'serial_port',
            default_value='/dev/ttyACM0',
            description='Arduino port'),

        node_robot_state_publisher
    ])
