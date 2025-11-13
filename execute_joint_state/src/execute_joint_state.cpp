/************************************************
 ExecuteJointState file code
 This file which operate rotation of robot arm
 represents one node of the entire
 demonstrator
 ************************************************/

// ROS headers
#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <fanuc_grinding_execute_joint_state/srv/execute_joint_state_service.hpp>

std::shared_ptr<moveit::planning_interface::MoveGroupInterface> move_group;

/**
 * This is the service function that is called whenever a request is received
 * @param req[in]
 * @param res[out]
 */
void moveRobotExecuteJointState(
    const std::shared_ptr<fanuc_grinding_execute_joint_state::srv::ExecuteJointStateService::Request> req,
    std::shared_ptr<fanuc_grinding_execute_joint_state::srv::ExecuteJointStateService::Response> res)
{
  // We create a joint state and fill it with the request of JointState
  std::vector<double> joint_state;
  for (unsigned i = 0; i < req->jointstate.size(); ++i)
  {
    joint_state.push_back(req->jointstate[i]);
  }

  // Give the joint state to execute
  move_group->setJointValueTarget(joint_state);

  // move robot, if there is a problem ( reach axis limit, detect collision ... ),
  // it will reach the nearest joint and will return false
  moveit::planning_interface::MoveGroupInterface::Plan plan;
  bool success = (move_group->plan(plan) == moveit::core::MoveItErrorCode::SUCCESS);

  if (!success || move_group->execute(plan) != moveit::core::MoveItErrorCode::SUCCESS)
  {
    res->returnstatus = false;
    res->returnmessage = "Cannot reach joint values";
    return;
  }

  res->returnstatus = true;
  res->returnmessage = "";
}

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("execute_joint_state");

  // Initialize move group
  move_group = std::make_shared<moveit::planning_interface::MoveGroupInterface>(node, "manipulator");
  move_group->setPlannerId("RRTConnectkConfigDefault");
  move_group->setPoseReferenceFrame("base");
  move_group->setPlanningTime(2.0);

  // Create service server and wait for incoming requests
  auto service = node->create_service<fanuc_grinding_execute_joint_state::srv::ExecuteJointStateService>(
    "execute_joint_state_service", &moveRobotExecuteJointState);

  RCLCPP_INFO(node->get_logger(), "Execute joint state service ready.");
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
