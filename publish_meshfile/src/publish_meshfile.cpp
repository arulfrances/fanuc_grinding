/************************************************
Publish_meshfile file code
This file which displays the CAD mesh in rviz
represents one node of the entire
demonstrator
************************************************/

// ROS headers
#include <rclcpp/rclcpp.hpp>
#include <visualization_msgs/msg/marker.hpp>
#include <sensor_msgs/msg/point_cloud2.hpp>
#include <pcl_conversions/pcl_conversions.h>

#include <fanuc_grinding_publish_meshfile/srv/publish_meshfile_service.hpp>

// PCL headers
#include <pcl/point_cloud.h>
#include <pcl/io/ply_io.h>
#include <pcl/io/vtk_lib_io.h>
#include <pcl/PolygonMesh.h>

#include <memory>

std::shared_ptr<rclcpp::Node> node;
rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr marker_pub;
rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr pc_pub;

typedef pcl::PointXYZ PointXYZ;
typedef pcl::PointCloud<PointXYZ> PointCloudXYZ;

/**
 * This is the service function that is called whenever a request is received
 * @param req[in]
 * @param res[out]
 */
void publishMeshFile(
    const std::shared_ptr<fanuc_grinding_publish_meshfile::srv::PublishMeshfileService::Request> req,
    std::shared_ptr<fanuc_grinding_publish_meshfile::srv::PublishMeshfileService::Response> res)
{
  if (req->colora <= 0.1)
    RCLCPP_WARN(node->get_logger(), "publishMeshFile: Alpha is set to 0, mesh will be invisible!");

  pcl::PolygonMesh mesh;
  std::string mesh_name = req->meshname;

  if (mesh_name.substr(mesh_name.find_last_of(".") + 1) == "ply")
  {
    if (pcl::io::loadPLYFile(mesh_name, mesh))
    {
      RCLCPP_ERROR(node->get_logger(), "publishMeshFile: Could not read PLY file");
      res->returnstatus = false;
      res->returnmessage = "Could not read PLY file";
      return;
    }
  }
  else
  {
    pcl::io::loadPolygonFile(mesh_name, mesh);
  }

  if(mesh.polygons.size() == 0)
  {
    RCLCPP_WARN(node->get_logger(), "publishMeshFile: There is no polygon in file, publishing a point cloud");
    pc_pub = node->create_publisher<sensor_msgs::msg::PointCloud2>(req->markername,
      rclcpp::QoS(1).transient_local());

    sensor_msgs::msg::PointCloud2 cloud_msg;
    pcl_conversions::moveFromPCL(mesh.cloud, cloud_msg);
    cloud_msg.header.frame_id = "base_link";
    cloud_msg.header.stamp = node->now();
    pc_pub->publish(cloud_msg);
  }
  else
  {
    marker_pub = node->create_publisher<visualization_msgs::msg::Marker>(req->markername,
      rclcpp::QoS(1).transient_local());

    visualization_msgs::msg::Marker marker;
    marker.header.frame_id = "base_link";
    marker.header.stamp = node->now();
    marker.id = 0;

    marker.type = visualization_msgs::msg::Marker::MESH_RESOURCE;
    marker.action = visualization_msgs::msg::Marker::ADD;
    marker.pose.position.x = req->posx;
    marker.pose.position.y = req->posy;
    marker.pose.position.z = req->posz;
    marker.pose.orientation.x = req->rotx;
    marker.pose.orientation.y = req->roty;
    marker.pose.orientation.z = req->rotz;
    marker.pose.orientation.w = req->rotw;
    marker.scale.x = 1;
    marker.scale.y = 1;
    marker.scale.z = 1;
    marker.color.a = req->colora; // Don't forget to set the alpha!
    marker.color.r = req->colorr;
    marker.color.g = req->colorg;
    marker.color.b = req->colorb;
    marker.lifetime = rclcpp::Duration(0, 0);  // Forever
    // Only if using a MESH_RESOURCE marker type:
    marker.mesh_resource = "file://" + mesh_name;
    marker_pub->publish(marker);
  }

  // Wait for subscribers
  int wait_count = 0;
  while ((marker_pub && marker_pub->get_subscription_count() < 1) ||
         (pc_pub && pc_pub->get_subscription_count() < 1))
  {
    if (wait_count++ > 5) {
      RCLCPP_WARN(node->get_logger(), "publishMeshFile: No subscriber to the marker: %s", req->markername.c_str());
      if (!req->waitforsubscriber)
        break;
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
  }

  res->returnstatus = true;
  res->returnmessage = req->markername + " published";
}

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  node = rclcpp::Node::make_shared("publish_meshfile");

  // Create service server and wait for incoming requests
  auto service = node->create_service<fanuc_grinding_publish_meshfile::srv::PublishMeshfileService>(
    "publish_meshfile_service", &publishMeshFile);

  RCLCPP_INFO(node->get_logger(), "Publish meshfile service ready.");
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
