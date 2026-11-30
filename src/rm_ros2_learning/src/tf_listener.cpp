
#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"

#include "tf2/exceptions.h"
#include "tf2/time.h"

#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"

using namespace std::chrono_literals;

class TfListener : public rclcpp::Node
{
public:
    TfListener() : Node("tf_listener")
    {
        // 创建 TF 缓存
        tf_buffer_ =
            std::make_unique<tf2_ros::Buffer>(this->get_clock());

        // 创建 TF 监听器，已经封装了订阅和数据写入的工作
        tf_listener_ =
            std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

        // 每隔 500ms 查询一次
        timer_ = this->create_wall_timer(
            500ms,
            [this]() {
                lookupTransform();
            });
    }

private:
    void lookupTransform()
    {
        try//尝试执行代码，如果失败就转到catch
        {
            // 查询 world 到 base_link 的变换
            auto transform = tf_buffer_->lookupTransform(
                "world",//target_frame 目标坐标系
                "base_link",//source_frame 源坐标系
                tf2::TimePointZero//查询最新的变换，不是查询每次变换，这里没做时间戳对齐
            );//查询baselink在world坐标系下的位置和姿态

            RCLCPP_INFO(
                this->get_logger(),
                "Base in World: x=%.2f, y=%.2f, z=%.2f",
                transform.transform.translation.x,
                transform.transform.translation.y,
                transform.transform.translation.z
            );
        }
        catch (const tf2::TransformException & ex)//捕获异常
        {
            RCLCPP_WARN(
                this->get_logger(),
                "TF lookup failed: %s",
                ex.what()//异常对象提供的成员函数，获取错误描述
            );
        }
    }

    std::unique_ptr<tf2_ros::Buffer> tf_buffer_;

    std::shared_ptr<tf2_ros::TransformListener> tf_listener_;

    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<TfListener>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}
