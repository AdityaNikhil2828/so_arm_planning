# so_arm_planning

MoveIt 2 planning and pick-and-place demo for the SO-ARM100 in RViz (mock hardware).

Tested with ROS 2 Humble and MoveIt 2.5.x (built from source).

## Setup
```bash
mkdir -p ~/ws_so_arm/src && cd ~/ws_so_arm/src
git clone --recurse-submodules https://github.com/JafarAbdi/ros2_so_arm100
git clone <this repo URL> so_arm_planning
cd ros2_so_arm100 && git apply ../so_arm_planning/patches/so_arm100_humble_fixes.patch
cd ~/ws_so_arm && rosdep install --from-paths src --ignore-src -r -y
colcon build --symlink-install && source install/setup.bash
```

## Run
```bash
# Terminal 1
ros2 launch so_arm100_moveit_config demo.launch.py hardware_type:=mock_components
# Terminal 2
ros2 launch so_arm_planning plan_demo.launch.py
ros2 launch so_arm_planning pick_place.launch.py
```

The patch makes the community config compatible with Humble (OMPL adapter format in
`ompl_planning.yaml`, and the missing `pilz_cartesian_limits.yaml`).
