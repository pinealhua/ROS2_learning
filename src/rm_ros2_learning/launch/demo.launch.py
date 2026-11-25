
import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description(): #定义一个py函数 启动哪些程序和加载配置

    # 找到当前功能包的安装位置
    package_dir = get_package_share_directory(
        'rm_ros2_learning'
    )

    # 拼接 YAML 配置文件路径
    config_file = os.path.join(
        package_dir,
        'config',
        'parameter_demo.yaml'
    )

    # Publisher 节点   这里node仅仅负责进行启动参数的配置
    publisher_node = Node(
        package='rm_ros2_learning',
        executable='status_publisher',
        name='status_publisher',
        output='screen'
    )

    # Subscriber 节点
    subscriber_node = Node(
        package='rm_ros2_learning',
        executable='status_subscriber',
        name='status_subscriber',
        output='screen'
    )

    # Parameter 节点
    parameter_node = Node(
        package='rm_ros2_learning',
        executable='parameter_demo',
        name='parameter_demo',
        parameters=[config_file], #在这里指定配置文件
        output='screen'
    )

    # 返回需要启动的所有节点
    return LaunchDescription([
        publisher_node,
        subscriber_node,
        parameter_node
    ])
