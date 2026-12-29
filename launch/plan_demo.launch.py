import os
import yaml
import xacro
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    desc_share = get_package_share_directory("so_arm100_description")
    moveit_share = get_package_share_directory("so_arm100_moveit_config")

    robot_description = xacro.process_file(
        os.path.join(desc_share, "urdf", "so_arm100.urdf.xacro"),
        mappings={"hardware_type": "mock_components"},
    ).toxml()

    with open(os.path.join(moveit_share, "config", "so_arm100.srdf")) as f:
        robot_description_semantic = f.read()

    with open(os.path.join(moveit_share, "config", "kinematics.yaml")) as f:
        kinematics = yaml.safe_load(f)

    node = Node(
        package="so_arm_planning",
        executable="plan_demo",
        output="screen",
        parameters=[
            {"robot_description": robot_description},
            {"robot_description_semantic": robot_description_semantic},
            {"robot_description_kinematics": kinematics},
        ],
    )
    return LaunchDescription([node])
