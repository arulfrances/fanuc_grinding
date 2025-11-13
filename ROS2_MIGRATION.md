# ROS2 Migration Guide for fanuc_grinding

This document describes the migration of the fanuc_grinding package from ROS1 (Indigo) to ROS2.

## Overview

The fanuc_grinding package has been migrated to work with ROS2. This migration includes updates to:
- Build system (catkin → ament_cmake)
- Package manifests (format 2 → format 3)
- C++ API (roscpp → rclcpp)
- TF library (tf → tf2)
- MoveIt (MoveIt1 → MoveIt2)

## Migration Status

### ✅ Completed Packages

1. **fanuc_grinding** (meta-package)
   - Updated to ament_cmake
   - Package format 3

2. **fanuc_grinding_alignment**
   - Build files migrated
   - C++ code migrated to rclcpp
   - Service definitions compatible

3. **fanuc_grinding_comparison**
   - Build files migrated
   - C++ code migrated to rclcpp
   - Service definitions compatible

4. **fanuc_grinding_execute_joint_state**
   - Build files migrated
   - C++ code migrated to rclcpp and MoveIt2
   - tf → tf2 migration

5. **fanuc_grinding_post_processor**
   - Build files migrated
   - C++ code migrated to rclcpp
   - tf_conversions → tf2_eigen migration

6. **fanuc_grinding_publish_meshfile**
   - Build files migrated
   - C++ code migrated to rclcpp
   - PCL integration updated for ROS2

7. **fanuc_grinding_path_planning**
   - Build files migrated (package.xml, CMakeLists.txt)
   - ⚠️ C++ source requires manual migration (complex MoveIt2 + PCL + VTK integration)

8. **fanuc_grinding_scanning**
   - Build files migrated (package.xml, CMakeLists.txt)
   - ⚠️ C++ source requires manual migration (complex MoveIt2 + PCL integration)

### ⚠️ Requires Additional Work

9. **fanuc_grinding_rviz_plugin**
   - ⚠️ Requires complete rewrite for RViz2
   - RViz2 plugin API is significantly different from RViz1
   - Qt integration changes needed
   - See "RViz Plugin Migration" section below

10. **Launch Files**
    - ⚠️ XML launch files need conversion to Python
    - See "Launch File Migration" section below

## Key API Changes

### ROS Node Initialization
```cpp
// ROS1
ros::init(argc, argv, "node_name");
ros::NodeHandle node;

// ROS2
rclcpp::init(argc, argv);
auto node = rclcpp::Node::make_shared("node_name");
```

### Service Servers
```cpp
// ROS1
bool callback(pkg::Service::Request &req, pkg::Service::Response &res) { ... }
ros::ServiceServer service = node.advertiseService("service_name", callback);

// ROS2
void callback(const std::shared_ptr<pkg::srv::Service::Request> req,
              std::shared_ptr<pkg::srv::Service::Response> res) { ... }
auto service = node->create_service<pkg::srv::Service>("service_name", &callback);
```

### Logging
```cpp
// ROS1
ROS_INFO("message");
ROS_WARN_STREAM("message " << variable);

// ROS2
RCLCPP_INFO(node->get_logger(), "message");
RCLCPP_WARN(node->get_logger(), "message %s", variable.c_str());
```

### Spinning
```cpp
// ROS1
ros::spin();
ros::AsyncSpinner spinner(1);
spinner.start();

// ROS2
rclcpp::spin(node);
// For multi-threaded: rclcpp::executors::MultiThreadedExecutor
```

### Message Field Names
ROS2 uses lowercase with underscores for message fields:
```cpp
// ROS1
req.ReturnStatus
req.JointState

// ROS2
req->returnstatus
req->jointstate
```

## MoveIt Migration

### MoveGroup Interface
```cpp
// ROS1
#include <moveit/move_group_interface/move_group.h>
move_group_interface::MoveGroup group("manipulator");

// ROS2
#include <moveit/move_group_interface/move_group_interface.h>
auto move_group = std::make_shared<moveit::planning_interface::MoveGroupInterface>(node, "manipulator");
```

### Planning and Execution
```cpp
// ROS1
group->move();

// ROS2
moveit::planning_interface::MoveGroupInterface::Plan plan;
bool success = (move_group->plan(plan) == moveit::core::MoveItErrorCode::SUCCESS);
if (success) {
    move_group->execute(plan);
}
```

## TF Migration (tf → tf2)

```cpp
// ROS1
#include <tf/transform_listener.h>
#include <tf_conversions/tf_eigen.h>
tf::poseMsgToEigen(pose_msg, eigen_pose);

// ROS2
#include <tf2_ros/transform_listener.h>
#include <tf2_eigen/tf2_eigen.hpp>
eigen_pose = tf2::transformToEigen(pose_msg);
```

## RViz Plugin Migration

The RViz plugin (fanuc_grinding_rviz_plugin) requires significant changes:

1. **Plugin Base Class**: `rviz::Panel` → `rviz_common::Panel`
2. **Display Context**: Different API in RViz2
3. **Qt Integration**: May require Qt5 → Qt6 migration
4. **Service Clients**: Must use rclcpp service clients

### Recommended Approach
1. Create new RViz2 plugin from scratch using RViz2 templates
2. Port UI layout from existing plugin
3. Migrate service call logic to rclcpp
4. Test with RViz2

## Launch File Migration

ROS2 uses Python launch files instead of XML:

### Example Conversion
```xml
<!-- ROS1 -->
<launch>
  <node name="node_name" pkg="package_name" type="executable_name"/>
  <param name="param_name" value="param_value"/>
</launch>
```

```python
# ROS2
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='package_name',
            executable='executable_name',
            name='node_name',
            parameters=[{'param_name': 'param_value'}]
        )
    ])
```

## Dependencies

### External Dependencies
These ROS1 packages need ROS2 equivalents:
- `industrial_core` → May not have direct ROS2 port
- `fanuc` → Check for ROS2-compatible fanuc packages
- `fanuc_experimental` → May need porting
- `industrial_robot_simulator` → Use ROS2 alternatives
- `joint_state_publisher` → Available in ROS2
- `robot_state_publisher` → Available in ROS2

### Build Dependencies
- `bezier_library` → Needs ROS2 version
- `fanuc_post_processor_library` → Needs ROS2 version
- `rviz_visual_tools` → ROS2 version available

## Building

```bash
# Source ROS2
source /opt/ros/<ros2-distro>/setup.bash

# Build with colcon
cd ~/ros2_ws
colcon build --packages-select fanuc_grinding_alignment \
                             fanuc_grinding_comparison \
                             fanuc_grinding_execute_joint_state \
                             fanuc_grinding_post_processor \
                             fanuc_grinding_publish_meshfile

# Source workspace
source install/setup.bash
```

## Testing

After building, test each service node:

```bash
# Terminal 1
ros2 run fanuc_grinding_alignment fanuc_grinding_alignment

# Terminal 2
ros2 service list
ros2 service call /alignment_service fanuc_grinding_alignment/srv/AlignmentService "{}"
```

## Remaining Work

1. **Complete C++ Migration**:
   - path_planning/src/path_planning.cpp
   - scanning/src/scanning.cpp

2. **RViz Plugin**:
   - Complete rewrite for RViz2
   - Update all 6 widget files
   - Update plugin descriptor XML

3. **Launch Files**:
   - Convert r1000ia_sls_2.launch to Python
   - Update all include statements
   - Test with MoveIt2 config

4. **Testing**:
   - Integration testing with actual/simulated robot
   - Verify all service interfaces
   - Test complete grinding workflow

## Notes

- Message/service field names are auto-converted to lowercase in ROS2
- ROS2 requires C++17 (vs C++11 in ROS1)
- QoS (Quality of Service) settings may need tuning for reliable communication
- ROS2 uses DDS for communication (vs custom TCPROS in ROS1)

## References

- [ROS2 Migration Guide](https://docs.ros.org/en/rolling/The-ROS2-Project/Contributing/Migration-Guide.html)
- [MoveIt2 Migration Guide](https://moveit.picknik.ai/main/doc/how_to_guides/how_to_guides.html)
- [rclcpp Documentation](https://docs.ros.org/en/rolling/p/rclcpp/)
- [RViz2 Plugin Tutorial](https://github.com/ros2/rviz/tree/rolling/rviz_rendering)
