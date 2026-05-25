#include "rclcpp/rclcpp.hpp"
#include "village_interfaces/msg/novel.hpp"
#include "village_interfaces/srv/reception.hpp"

class Wang2 : public rclcpp::Node
{
public:
  Wang2();

private:
  rclcpp::Publisher<village_interfaces::msg::Novel>::SharedPtr novel_publisher_;
  rclcpp::Client<village_interfaces::srv::Reception>::SharedPtr reception_client_;
  rclcpp::TimerBase::SharedPtr timer_;

  void publish_novel()
  {
    auto novel = village_interfaces::msg::Novel();
    novel.content.data = "Hello ROS2 from wang2";
    novel_publisher_->publish(novel);
    RCLCPP_INFO(this->get_logger(), "Published novel: %s", novel.content.data.c_str());
  }

  void call_reception_service()
  {
    if (!reception_client_->service_is_ready()) {
      RCLCPP_WARN(this->get_logger(), "reception_service not available, skip");
      return;
    }

    auto request = std::make_shared<village_interfaces::srv::Reception::Request>();
    request->name = "wang2";
    request->money_request = 10;

    reception_client_->async_send_request(
      request,
      [this](rclcpp::Client<village_interfaces::srv::Reception>::SharedFuture future) {
        const auto response = future.get();
        if (response->result) {
          RCLCPP_INFO(
            this->get_logger(), "Reception successful, money given: %d", response->money_give);
        } else {
          RCLCPP_ERROR(this->get_logger(), "Reception failed");
        }
      });
  }
};

Wang2::Wang2()
: Node("wang2")
{
  RCLCPP_INFO(this->get_logger(), "Hello ROS2 from wang2");
  novel_publisher_ = this->create_publisher<village_interfaces::msg::Novel>("novel_topic", 10);
  reception_client_ = this->create_client<village_interfaces::srv::Reception>("reception_service");
  timer_ = this->create_wall_timer(std::chrono::seconds(2), [this]() {
      this->publish_novel();
      this->call_reception_service();
    });
}

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<Wang2>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
