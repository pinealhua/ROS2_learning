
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
    rclcpp_action::ClientGoalHandle<RotateAbsolute>;

class RotateClient : public rclcpp::Node
{
public:
    RotateClient()
    : Node("rotate_client")
    {
        client_ = rclcpp_action::create_client<RotateAbsolute>(
            this,
            "/turtle1/rotate_absolute"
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
        goal.theta = 0.14f;

        rclcpp_action::Client<RotateAbsolute>::SendGoalOptions options;

        options.goal_response_callback =
            std::bind(&RotateClient::goalResponseCallback, this, _1);

        options.feedback_callback =
            std::bind(&RotateClient::feedbackCallback, this, _1, _2);

        options.result_callback =
            std::bind(&RotateClient::resultCallback, this, _1);

        RCLCPP_INFO(this->get_logger(), "Sending rotation goal");

        client_->async_send_goal(goal, options);
    }

    void goalResponseCallback(
        GoalHandleRotate::SharedPtr goal_handle)
    {
        if (!goal_handle)
        {
            RCLCPP_ERROR(this->get_logger(), "Goal rejected");
            rclcpp::shutdown();
        }
        else
        {
            RCLCPP_INFO(this->get_logger(), "Goal accepted");
        }
    }

    void feedbackCallback(
        GoalHandleRotate::SharedPtr,
        const std::shared_ptr<const RotateAbsolute::Feedback> feedback)
    {
        RCLCPP_INFO(
            this->get_logger(),
            "Remaining: %.6f rad",
            feedback->remaining
        );
    }

    void resultCallback(
        const GoalHandleRotate::WrappedResult & result)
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
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<RotateClient>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}
