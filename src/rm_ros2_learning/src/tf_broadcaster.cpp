
#include <chrono>
#include <cmath>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2_ros/transform_broadcaster.h"

using namespace std::chrono_literals;

class TfBroadcaster : public rclcpp::Node
{
public:
    TfBroadcaster() : Node("tf_broadcaster")
    {
        // 创建 TF 发布器
        broadcaster_ =
            std::make_unique<tf2_ros::TransformBroadcaster>(*this);

        // 每隔 100ms 发布一次坐标变换
        timer_ = this->create_wall_timer(
            100ms,
            [this]() {
                publishTransform();
            });
    }

private:
    void publishTransform()
    {
        phase_ += 0.05;

        // 模拟机器人不断改变朝向
        double yaw = 0.5 * std::sin(phase_);

        geometry_msgs::msg::TransformStamped transform;

        // 时间戳
        transform.header.stamp = this->get_clock()->now();//给当前这个坐标打上时间戳

        // 父坐标系
        transform.header.frame_id = "world";

        // 子坐标系
        transform.child_frame_id = "base_link";

        // 平移
        transform.transform.translation.x =
            2.0 + 0.5 * std::sin(phase_);
        transform.transform.translation.y = 1.0;
        transform.transform.translation.z = 0.0;

        // 旋转（四元数）
        transform.transform.rotation.x = 0.0;
        transform.transform.rotation.y = 0.0;
        transform.transform.rotation.z = std::sin(yaw / 2.0);
        transform.transform.rotation.w = std::cos(yaw / 2.0);

        // 发布 TF
        broadcaster_->sendTransform(transform);
    }

    std::unique_ptr<tf2_ros::TransformBroadcaster> broadcaster_;
    rclcpp::TimerBase::SharedPtr timer_;

    double phase_{0.0};
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<TfBroadcaster>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}
