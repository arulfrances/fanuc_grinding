/************************************************
Post processor using fanuc_post_processor_library.
This file which operate post processor represents
one node of the entire demonstrator
************************************************/

// ROS headers
#include <rclcpp/rclcpp.hpp>
#include <ament_index_cpp/get_package_share_directory.hpp>
#include <tf2_eigen/tf2_eigen.hpp>
#include <geometry_msgs/msg/transform.hpp>
#include "fanuc_post_processor_library/fanuc_post_processor_library.hpp"
#include <fstream>

#include <fanuc_grinding_post_processor/srv/post_processor_service.hpp>

/**
 * This is the service function that is called whenever a request is received
 * @param req[in]
 * @param res[out]
 */
void postProcessor(const std::shared_ptr<fanuc_grinding_post_processor::srv::PostProcessorService::Request> req,
                   std::shared_ptr<fanuc_grinding_post_processor::srv::PostProcessorService::Response> res)
{
  std::vector<Eigen::Isometry3d, Eigen::aligned_allocator<Eigen::Isometry3d> > robot_poses_eigen;

  for (const auto &tmp : req->robotposes)
  {
    Eigen::Isometry3d pose;
    tf2::fromMsg(tmp, pose);
    pose.translation() += Eigen::Vector3d(0, 0, req->trajectoryzoffset);
    robot_poses_eigen.push_back(pose);
  }

  if (robot_poses_eigen.empty())
  {
    res->returnstatus = false;
    res->returnmessage = "Trajectory is empty";
    return;
  }

  if (robot_poses_eigen.size() != req->isgrindingpose.size())
  {
    res->returnstatus = false;
    res->returnmessage = "Trajectory is not correct";
    return;
  }

  FanucPostProcessor fanuc_pp;
  fanuc_pp.setProgramName(req->programname);
  fanuc_pp.setProgramComment(req->comment);

  unsigned int speed;
  const double grinding_disk_DO(3);

  // First pose is a machining pose, we have to switch on the DO
  fanuc_pp.appendDigitalOutput(grinding_disk_DO, true);
  fanuc_pp.appendWait(1);
  //speed = req->machiningspeed * 100;
  speed = 30;
  fanuc_pp.appendPoseCNT(FanucPostProcessor::JOINT, robot_poses_eigen[0], 1, speed, FanucPostProcessor::PERCENTAGE, 100);

  for (unsigned i = 1; i < robot_poses_eigen.size(); ++i)
  {
    // if the new point is an extrication point and the old one was a machining point, we have to switch off the DO
    if (req->isgrindingpose[i] == 0 && req->isgrindingpose[i - 1] == 1)
    {
      fanuc_pp.appendDigitalOutput(grinding_disk_DO, false);
      fanuc_pp.appendWait(1);
      speed = 50;//req->extricationspeed * 100;
    }
    // if the new point is an machining point and the old one was a extrication point, we have to switch on the DO
    else if (req->isgrindingpose[i] == 1 && req->isgrindingpose[i - 1] == 0)
    {
      fanuc_pp.appendDigitalOutput(grinding_disk_DO, true);
      fanuc_pp.appendWait(1);
      speed = 30;//req->machiningspeed * 100;
    }
    fanuc_pp.appendPoseCNT(FanucPostProcessor::JOINT, robot_poses_eigen[i], i + 1, speed, FanucPostProcessor::PERCENTAGE, 100);
  }

  std::string program;
  fanuc_pp.generateProgram(program);

  // TODO: Check if writing in a .ls file works
  std::ofstream tp_program_file;
  std::string file_location = req->programlocation + req->programname;

  tp_program_file.open(file_location.c_str(), std::ios::out);
  // We check if file have been opened correctly
  if (tp_program_file.bad())
  {
    res->returnstatus = false;
    res->returnmessage = "Cannot open/create TP program file";
    return;
  }

  tp_program_file << program; // We put program into TP program file
  tp_program_file.close();

  if (!req->upload)
  {
    res->returnstatus = true;
    res->returnmessage = "Program generated";
    return;
  }

  // TODO: Try to upload
  RCLCPP_INFO(rclcpp::get_logger("post_processor"), "Try to upload program on IP address: %s", req->ipadress.c_str());
  if (!fanuc_pp.uploadToFtp(req->ipadress))
  {
    res->returnstatus = false;
    res->returnmessage = "Cannot upload the program on IP address: " + req->ipadress;
    return;
  }

  res->returnstatus = true;
  res->returnmessage = "Program generated and uploaded";
}

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  auto node = rclcpp::Node::make_shared("post_processor");

  // Create service server and wait for incoming requests
  auto service = node->create_service<fanuc_grinding_post_processor::srv::PostProcessorService>(
    "post_processor_service", &postProcessor);

  RCLCPP_INFO(node->get_logger(), "Post processor service ready.");
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
