#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include <cmath>

class TurtlePublisher : public rclcpp::Node
{
public:
    TurtlePublisher()
    : Node("turtle_publisher"), time_(0), phase_(0), stem_prepared_(false)
    {
        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(50),
            std::bind(&TurtlePublisher::timer_callback, this));
        RCLCPP_INFO(this->get_logger(), "");
    }

private:
    void timer_callback()
    {
        auto msg = geometry_msgs::msg::Twist();
        double t = time_ * 0.05;

        if (phase_ == 0)
        {
            msg.linear.x = 1.0;
            msg.angular.z = 1.0;
            
            RCLCPP_INFO(this->get_logger(), 
                "Phase 0 (Circle) | t=%.2f | linear.x=%.2f | angular.z=%.2f", 
                t, msg.linear.x, msg.angular.z);
            
            if (t >= 6.28)
            {
                phase_ = 1;
                time_ = 0;
                RCLCPP_INFO(this->get_logger(), "");
            }
        }
        else if (phase_ == 1)
        {
            int num_petals = 8;
            double petal_angle = 10.0 * M_PI / num_petals;
            int current_petal = static_cast<int>(t / petal_angle);
            double t_in_petal = fmod(t, petal_angle);
            double petal_phase = t_in_petal / petal_angle;
            
            if (current_petal < num_petals)
            {
                double oval_curve = std::sin(petal_phase * M_PI);
                msg.linear.x = 1.5 * oval_curve;
                msg.angular.z = 1.0;
                
                RCLCPP_INFO(this->get_logger(), 
                    "Phase 1 (Petals) | petal=%d | phase=%.2f | linear.x=%.2f", 
                    current_petal, petal_phase, msg.linear.x);
            }
            else
            {
                phase_ = 2;
                time_ = 0;
                RCLCPP_INFO(this->get_logger(), "");
            }
        }
        else if (phase_ == 2)
        {
            if (!stem_prepared_)
            {
                msg.linear.x = 0.0;
                msg.angular.z = -1.0;
                
                RCLCPP_INFO(this->get_logger(), 
                    "Phase 2a (Rotating) | t=%.2f | angular.z=%.2f", 
                    t, msg.angular.z);
                
                if (t >= 1.57)
                {
                    stem_prepared_ = true;
                    time_ = 0;
                    RCLCPP_INFO(this->get_logger(), "");
                }
            }
            else
            {
                msg.linear.x = 1.0;
                msg.angular.z = 0.0;
                
                RCLCPP_INFO(this->get_logger(), 
                    "Phase 2b (Stem) | t=%.2f | linear.x=%.2f", 
                    t, msg.linear.x);
                
                if (t >= 4.0)
                {
                    phase_ = 3;
                    msg.linear.x = 0.0;
                    msg.angular.z = 0.0;
                    RCLCPP_INFO(this->get_logger(), "");
                }
            }
        }
        else
        {
            msg.linear.x = 0.0;
            msg.angular.z = 0.0;
        }

        publisher_->publish(msg);
        time_++;
    }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    int time_;
    int phase_;
    bool stem_prepared_;
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<TurtlePublisher>());
    rclcpp::shutdown();
    return 0;
}
