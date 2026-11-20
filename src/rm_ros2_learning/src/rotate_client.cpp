
#include <chrono>
#include <functional>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "turtlesim/action/rotate_absolute.hpp"

using namespace std::chrono_literals;
using std::placeholders::_1;
using std::placeholders::_2;

using RotateAbsolute = turtlesim::action::RotateAbsolute;
using GoalHandleRotate =
    rclcpp_action::ClientGoalHandle<RotateAbsolute>;  //goalhandle目标句柄，需要取消哪个目标，就传入目标句柄

class RotateClient : public rclcpp::Node
{
public:
    RotateClient()
    : Node("rotate_client")
    {
        client_ = rclcpp_action::create_client<RotateAbsolute>(
            this,
            "practice_rotate"
        );

        timer_ = this->create_wall_timer(
            1s,
            std::bind(&RotateClient::sendGoal, this)
        );
    }

private:
    void sendGoal()
    {
        timer_->cancel();

        if (!client_->wait_for_action_server(5s))
        {
            RCLCPP_ERROR(
                this->get_logger(),
                "Action Server not available"
            );
            rclcpp::shutdown();
            return;
        }

        RotateAbsolute::Goal goal;
        goal.theta = 3.14f;

        rclcpp_action::Client<RotateAbsolute>::SendGoalOptions options;

        options.goal_response_callback =
            std::bind(&RotateClient::goalResponseCallback, this, _1);

        options.feedback_callback =
            std::bind(&RotateClient::feedbackCallback, this, _1, _2);

        options.result_callback =
            std::bind(&RotateClient::resultCallback, this, _1);

        RCLCPP_INFO(this->get_logger(), "Sending rotation goal");

        client_->async_send_goal(goal, options); //goal任务目标 option处理目标响应的回调设置
        //这里client向server发送目标请求，每次调用这个函数的时候会生成一个goal_id，根据goal_id进行匹配
    }

    void goalResponseCallback(
        GoalHandleRotate::SharedPtr goal_handle)//知道目标是否被接收并且获得目标句柄
    {
        if (!goal_handle)
        {
            RCLCPP_ERROR(this->get_logger(), "Goal rejected");
            rclcpp::shutdown();
        }//不接受就是一个nullptr
        else
        {
            RCLCPP_INFO(this->get_logger(), "Goal accepted");
        }
    }

    void feedbackCallback(
        GoalHandleRotate::SharedPtr goal_handle, //这条反馈属于哪个goal，有可能属于多个目标
        const std::shared_ptr<const RotateAbsolute::Feedback> feedback)//目标执行怎么样
    {                               //client收到feedback之后进行回调
        RCLCPP_INFO(
            this->get_logger(),
            "Remaining: %.6f rad",
            feedback->remaining
        );

        feedback_count_++;

         if (feedback_count_ >= 10 && !cancel_requested_)
    {
        cancel_requested_ = true;

        RCLCPP_WARN(
            this->get_logger(),
            "Requesting goal cancellation!"
        );

        client_->async_cancel_goal(goal_handle);
    }

    }

    void resultCallback(
        const GoalHandleRotate::WrappedResult & result)//打包过的结果，已经包含了目标句柄，所以不用直接接收
    {
        switch (result.code)
        {
        case rclcpp_action::ResultCode::SUCCEEDED:
            RCLCPP_INFO(
                this->get_logger(),
                "Finished! Delta: %.6f rad",
                result.result->delta
            );
            break;

        case rclcpp_action::ResultCode::ABORTED:
            RCLCPP_ERROR(this->get_logger(), "Goal aborted");
            break;

        case rclcpp_action::ResultCode::CANCELED:
            RCLCPP_WARN(this->get_logger(), "Goal canceled");
            break;

        default:
            RCLCPP_ERROR(this->get_logger(), "Unknown result");
            break;
        }

        rclcpp::shutdown();
    }

    rclcpp_action::Client<RotateAbsolute>::SharedPtr client_;
    rclcpp::TimerBase::SharedPtr timer_;
    int feedback_count_{0};
    bool cancel_requested_{false};//成员变量初始化的写法
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<RotateClient>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}
