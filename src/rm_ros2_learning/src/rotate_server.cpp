
#include <algorithm>
#include <functional>
#include <memory>
#include <thread>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "turtlesim/action/rotate_absolute.hpp"

using RotateAbsolute = turtlesim::action::RotateAbsolute;
using GoalHandleRotate =
    rclcpp_action::ServerGoalHandle<RotateAbsolute>;

using std::placeholders::_1;
using std::placeholders::_2;

class RotateServer : public rclcpp::Node
{
public:
    RotateServer()
    : Node("rotate_server")
    {
        server_ = rclcpp_action::create_server<RotateAbsolute>(
            this,
            "/practice_rotate",
            std::bind(&RotateServer::handle_goal, this, _1, _2),
            std::bind(&RotateServer::handle_cancel, this, _1),
            std::bind(&RotateServer::handle_accepted, this, _1)
        );

        RCLCPP_INFO(this->get_logger(), "Action Server ready");
    }

private:
    // 1. 收到 Goal，决定是否接受
    rclcpp_action::GoalResponse handle_goal(
        const rclcpp_action::GoalUUID & uuid,//这次goal的唯一标识
        std::shared_ptr<const RotateAbsolute::Goal> goal)//client发送的目标数据
    {
        (void)uuid;//暂时不使用uuid这个变量，防止编译器报错

        RCLCPP_INFO(
            this->get_logger(),
            "Received goal: %.2f",
            goal->theta
        );

        if (goal->theta <= 0.0f)
        {
            return rclcpp_action::GoalResponse::REJECT;
        }

        return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
    }

    // 2. 收到取消请求
    rclcpp_action::CancelResponse handle_cancel(
        const std::shared_ptr<GoalHandleRotate> goal_handle)
    {
        (void)goal_handle;

        RCLCPP_WARN(
            this->get_logger(),
            "Cancel request received"
        );

        return rclcpp_action::CancelResponse::ACCEPT;//只负责接受请求，执行停止在下面
    }

    // 3. Goal 接受后，启动任务
    void handle_accepted(
        const std::shared_ptr<GoalHandleRotate> goal_handle)
    {
        std::thread( //创建线程，让耗时时间长的在另一个线程执行，避免长时间占住回调线程
            [this, goal_handle]() //lambda捕获，新线程使用节点对象和这次任务的goalhandle
            {
                execute(goal_handle);
            }
        ).detach();//让新线程独立运行
    }

    // 4. 执行任务并发布 Feedback
    void execute(
        const std::shared_ptr<GoalHandleRotate> goal_handle)
    {
        auto goal = goal_handle->get_goal();//读取目标数据

        auto feedback =
            std::make_shared<RotateAbsolute::Feedback>();

        auto result =
            std::make_shared<RotateAbsolute::Result>();

        float progress = 0.0f;
        const float target = goal->theta;

        rclcpp::Rate rate(5);

        while (rclcpp::ok() && progress < target)
        {
            // 检查是否收到取消请求
            if (goal_handle->is_canceling())//检查是否正在取消状态
            {
                result->delta = progress;
                goal_handle->canceled(result);//将这个goal标记为已取消并且提供最后结果

                RCLCPP_WARN(
                    this->get_logger(),
                    "Goal canceled"
                );
                return;
            }

            // 模拟任务进度
            progress = std::min(target, progress + 0.1f);

            feedback->remaining = target - progress;

            goal_handle->publish_feedback(feedback);//发布goal的执行反馈

            rate.sleep();
        }

        // 任务成功完成
        if (rclcpp::ok())
        {
            result->delta = progress;
            goal_handle->succeed(result);

            RCLCPP_INFO(
                this->get_logger(),
                "Goal succeeded"
            );
        }
    }

    rclcpp_action::Server<RotateAbsolute>::SharedPtr server_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<RotateServer>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}
