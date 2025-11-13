 [![Institut Maupertuis logo](https://avatars1.githubusercontent.com/u/12760694?v=3&s=80)](http://www.institutmaupertuis.fr) Fanuc grinding
==============

# Travis CI

[![Travis-CI](https://api.travis-ci.org/InstitutMaupertuis/fanuc_grinding.svg?branch=indigo-devel)](https://travis-ci.org/InstitutMaupertuis/fanuc_grinding/branches)

This is a ROS2 package of a Fanuc R1000iA 80f with a grinding end effector and a 3D sensor mounted on the end effector.
This package aims to allow to automatically grind mechanical defects of parts given their CAD model.

**Note:** This package has been migrated to ROS2. For the original ROS1 version, see the `indigo-devel` branch.

![fanuc_grinding](documentation/fanuc_grinding.png)

The [documentation](documentation/README.md) folder contains explanations about how this package works.

Directories in the project
--------------------------

| Directory  | Description
------------ | -----------
`alignment` | Description/implementation of the alignment service
`comparison` | Description/implementation of the comparison service
`documentation` | Contains explication about this package usage
`execute_joint_state` | Description/implementation of a service to move the robot to a specific joint defined pose
`fanuc_grinding` | Contains the meta-package files
`path_planning` | Description/implementation of the path planning service. This makes use of the `bezier` package
`post_processor` | Description/implementation of the post processor service to create a Fanuc TP program. This makes use of the `fanuc_post_processor` package
`publish_meshfile` | Description/implementation of a service that publishes meshes/point clouds on markers
`rviz_plugin` | Contains the definition and implementation of the grinding RViz plugin
`scanning`| Description/implementation of the scanning service, the RViz plugin also allows to load a mesh/point cloud.

Dependencies
------------
- [ROS2](https://docs.ros.org/en/rolling/Installation.html) (Humble or later recommended)
- [`moveit2`](https://moveit.picknik.ai/)
- [`industrial-core`](http://wiki.ros.org/industrial_core) (ROS2 version if available)
- [`fanuc`](http://wiki.ros.org/fanuc) (ROS2 version if available)
- [`institut_maupertuis_robots_descriptions`](https://github.com/InstitutMaupertuis/institut_maupertuis_robots_descriptions) (may need ROS2 migration)
- [`bezier`](https://github.com/ros-industrial-consortium/bezier) (ROS2 version required)
- [`fanuc_post_processor`](https://github.com/InstitutMaupertuis/fanuc_post_processor) (ROS2 version required)
- PCL (Point Cloud Library)
- VTK
- yaml-cpp

**Migration Status:** This package has been partially migrated to ROS2. See [ROS2_MIGRATION.md](ROS2_MIGRATION.md) for details.

**Tested Platforms:**
- Ubuntu 22.04 with ROS2 Humble (recommended)
- Ubuntu 24.04 with ROS2 Jazzy

The package was designed to be used with a Fanuc R1000iA-80f robot, however it should be easy to port it to other ROS2 compatible robots.

Install
-------
Install the dependencies by cloning the repositories into your ROS2 workspace.

`cd` to your ROS2 workspace source directory:
```bash
# Clone the repository
git clone https://github.com/arulfrances/fanuc_grinding.git

# Install dependencies (adjust for your ROS2 distro)
sudo apt update
sudo apt install ros-${ROS_DISTRO}-moveit \
                 ros-${ROS_DISTRO}-rviz-visual-tools \
                 ros-${ROS_DISTRO}-pcl-ros \
                 ros-${ROS_DISTRO}-tf2-eigen \
                 libyaml-cpp-dev \
                 libpcl-dev \
                 libvtk9-dev

# Build with colcon
cd ..
colcon build --packages-select \
    fanuc_grinding_alignment \
    fanuc_grinding_comparison \
    fanuc_grinding_execute_joint_state \
    fanuc_grinding_post_processor \
    fanuc_grinding_publish_meshfile

# Source the workspace
source install/setup.bash
```

**Note:** Some packages (path_planning, scanning, rviz_plugin) require additional migration work. See [ROS2_MIGRATION.md](ROS2_MIGRATION.md) for details.

Usage
-----

**⚠️ Note:** Launch files are currently in ROS1 XML format and need migration to ROS2 Python format.

For now, run individual nodes manually:

```bash
# Terminal 1: Start alignment service
ros2 run fanuc_grinding_alignment fanuc_grinding_alignment

# Terminal 2: Start comparison service
ros2 run fanuc_grinding_comparison fanuc_grinding_comparison

# Terminal 3: Start execute joint state service
ros2 run fanuc_grinding_execute_joint_state fanuc_grinding_execute_joint_state

# Terminal 4: Start post processor service
ros2 run fanuc_grinding_post_processor fanuc_grinding_post_processor

# Terminal 5: Start publish meshfile service
ros2 run fanuc_grinding_publish_meshfile fanuc_grinding_publish_meshfile
```

To call a service:
```bash
ros2 service call /alignment_service fanuc_grinding_alignment/srv/AlignmentService "{}"
```

For simulation and real hardware usage with MoveIt2, please refer to MoveIt2 documentation and adapt the launch files.

Documentaton
------------
It is [here](documentation).
