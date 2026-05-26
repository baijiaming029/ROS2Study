from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    village_li_node = Node(
        package='village_li',
        executable='li4_node',
        name='village_li',
        output='screen',
    )
    village_wang_node = Node(
        package='village_wang',
        executable='wang2_node',
        name='wang2',
        output='screen',
    )
    return LaunchDescription([
        village_li_node,
        village_wang_node,
    ])
