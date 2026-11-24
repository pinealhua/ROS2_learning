
#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"

using namespace std::chrono_literals;

class ParameterDemo : public rclcpp::Node
{
public:
    ParameterDemo()
    : Node("parameter_demo")
    {
        // 声明两个参数及默认值
        this->declare_parameter<double>("max_speed", 0.5); //声明参数  参数类型  参数名称  参数默认值
        this->declare_parameter<bool>("enable_navigation", true);

        // 每隔一秒读取一次参数
        timer_ = this->create_wall_timer(
            1s,
            [this]() {  //lambda捕获，this捕获的是当前变量的指针
                showParameters();//省略了this->
            }
        );
    }

private:
    void showParameters()
    {
        // 读取参数
        double speed =
            this->get_parameter("max_speed").as_double();//以double类型获取当前节点的这个参数

        bool enabled =
            this->get_parameter("enable_navigation").as_bool();

        RCLCPP_INFO(
            this->get_logger(),
            "Max speed: %.2f, Navigation: %s",
            speed,
            enabled ? "ON" : "OFF"
        );
    }

    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<ParameterDemo>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}
