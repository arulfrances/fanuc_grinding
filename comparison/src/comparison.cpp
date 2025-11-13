/************************************************
Comparison file code
This file which operate comparison between
CAO and Num represents one node of the entire
demonstrator
************************************************/

// ROS headers
#include <rclcpp/rclcpp.hpp>
#include <fanuc_grinding_comparison/srv/comparison_service.hpp>

/**
 * This is the service function that is called whenever a request is received
 * @param req[in]
 * @param res[out]
 */
void comparison(const std::shared_ptr<fanuc_grinding_comparison::srv::ComparisonService::Request> req,
                std::shared_ptr<fanuc_grinding_comparison::srv::ComparisonService::Response> res)
{
  // Get parameters from the message and print them
  RCLCPP_WARN(rclcpp::get_logger("comparison"), "Comparison service called");

  res->returnstatus = true;
  res->returnmessage = "comparison";
}

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("comparison");

  // Create service server and wait for incoming requests
  auto service = node->create_service<fanuc_grinding_comparison::srv::ComparisonService>(
    "comparison_service", &comparison);

  RCLCPP_INFO(node->get_logger(), "Comparison service ready.");
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
