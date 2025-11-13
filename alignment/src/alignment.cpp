/************************************************
Alignment file code
This file which check alignment between
CAO and Num represents one node of the entire
demonstrator
************************************************/

// ROS headers
#include <rclcpp/rclcpp.hpp>
#include <fanuc_grinding_alignment/srv/alignment_service.hpp>

/**
 * This is the service function that is called whenever a request is received
 * @param req[in]
 * @param res[out]
 */
void align(const std::shared_ptr<fanuc_grinding_alignment::srv::AlignmentService::Request> req,
           std::shared_ptr<fanuc_grinding_alignment::srv::AlignmentService::Response> res)
{
  // Get parameters from the message and print them
  RCLCPP_WARN(rclcpp::get_logger("alignment"), "Alignment service called");

  res->returnstatus = false;
  res->returnmessage = "Alignment not implemented yet!";
}

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("alignment");

  // Create service server and wait for incoming requests
  auto service = node->create_service<fanuc_grinding_alignment::srv::AlignmentService>(
    "alignment_service", &align);

  RCLCPP_INFO(node->get_logger(), "Alignment service ready.");
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
