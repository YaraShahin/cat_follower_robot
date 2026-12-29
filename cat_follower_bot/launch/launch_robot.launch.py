import os

from ament_index_python.packages import get_package_share_directory


from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.conditions import UnlessCondition
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration

from launch_ros.actions import Node



def generate_launch_description():
    package_name='cat_follower_bot'

    rsp = IncludeLaunchDescription(
                PythonLaunchDescriptionSource([os.path.join(
                    get_package_share_directory(package_name),'launch','rsp.launch.py'
                )]), launch_arguments={
                    'use_mock_hardware': LaunchConfiguration('use_mock_hardware'),
                    'serial_port': LaunchConfiguration('serial_port'),
                }.items()
    )

    # Gets the robot_description from the topic that rsp publishes
    controller_manager = Node(
        package="controller_manager",
        executable="ros2_control_node",
        parameters=[os.path.join(get_package_share_directory(package_name),'config','controllers.yaml')],
        output='screen'
    )

    # Waits for the controller manager by itself
    controllers_spawner = Node(
        package="controller_manager",
        executable="spawner",
        arguments=[
            "joint_state_broadcaster", "diff_drive_controller",
            "--controller-ros-args", "-r /diff_drive_controller/cmd_vel:=/cmd_vel",
            "--controller-ros-args", "-r /diff_drive_controller/odom:=/odom",
        ],
        output='screen'
    )

    rviz = Node(
        package="rviz2",
        executable="rviz2",
        arguments=['-d', os.path.join(get_package_share_directory(package_name),'config','drive_bot.rviz')],
        condition=UnlessCondition(LaunchConfiguration('headless')),
        output='screen'
    )

    # Launch them all!
    return LaunchDescription([
        DeclareLaunchArgument(
            'use_mock_hardware',
            default_value='false',
            description='Simulate the motors if true, no Arduino needed'),
        DeclareLaunchArgument(
            'serial_port',
            default_value='/dev/ttyACM0',
            description='Arduino port'),
        DeclareLaunchArgument(
            'headless',
            default_value='false',
            description='Do not open rviz if true, for the pi over ssh'),

        rsp,
        controller_manager,
        controllers_spawner,
        rviz,
    ])
