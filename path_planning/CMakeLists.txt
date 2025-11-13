cmake_minimum_required(VERSION 3.8)
project(fanuc_grinding_path_planning)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(moveit_ros_planning_interface REQUIRED)
find_package(rviz_visual_tools REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_eigen REQUIRED)
find_package(bezier_library REQUIRED)
find_package(rosidl_default_generators REQUIRED)

find_package(PCL REQUIRED)
find_package(VTK REQUIRED COMPONENTS FiltersHybrid NO_MODULE)

# Generate services
rosidl_generate_interfaces(${PROJECT_NAME}
  "srv/PathPlanningService.srv"
  DEPENDENCIES geometry_msgs std_msgs
)

# Build executable
add_executable(${PROJECT_NAME} src/path_planning.cpp)
target_include_directories(${PROJECT_NAME} PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
  ${PCL_INCLUDE_DIRS}
  ${VTK_INCLUDE_DIRS})
target_compile_features(${PROJECT_NAME} PUBLIC c_std_99 cxx_std_17)
ament_target_dependencies(${PROJECT_NAME}
  rclcpp
  std_msgs
  geometry_msgs
  visualization_msgs
  moveit_ros_planning_interface
  rviz_visual_tools
  tf2
  tf2_eigen
  bezier_library)

target_link_libraries(${PROJECT_NAME}
  ${VTK_LIBRARIES}
  ${PCL_LIBRARIES}
  bezier_library
  bezier_grinding_surfacing)

# Link against the generated interfaces
rosidl_get_typesupport_target(cpp_typesupport_target ${PROJECT_NAME} "rosidl_typesupport_cpp")
target_link_libraries(${PROJECT_NAME} "${cpp_typesupport_target}")

install(TARGETS ${PROJECT_NAME}
  DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY srv
  DESTINATION share/${PROJECT_NAME})

ament_package()
