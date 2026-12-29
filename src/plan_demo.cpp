#include <rclcpp/rclcpp.hpp>
#include <moveit/move_group_interface/move_group_interface.h>
#include <thread>

int main(int argc, char** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::NodeOptions opts;
  opts.automatically_declare_parameters_from_overrides(true);
  auto node = rclcpp::Node::make_shared("plan_demo", opts);

  rclcpp::executors::SingleThreadedExecutor exec;
  exec.add_node(node);
  std::thread spinner([&exec]() { exec.spin(); });

  RCLCPP_INFO(node->get_logger(), "Creating MoveGroupInterface...");
  moveit::planning_interface::MoveGroupInterface group(node, "manipulator");
  RCLCPP_INFO(node->get_logger(), "MoveGroupInterface ready");

  group.setPlanningTime(5.0);
  group.setMaxVelocityScalingFactor(0.3);
  group.setMaxAccelerationScalingFactor(0.3);

  std::vector<double> joints = group.getCurrentJointValues();
  RCLCPP_INFO(node->get_logger(), "Got %zu joint values", joints.size());
  if (joints.empty()) {
    RCLCPP_ERROR(node->get_logger(), "No joint state, aborting");
    rclcpp::shutdown();
    spinner.join();
    return 1;
  }

  // Joint-space goal: base joint rotated by 0.5 rad
  joints[0] += 0.5;
  group.setJointValueTarget(joints);

  moveit::planning_interface::MoveGroupInterface::Plan plan;
  if (group.plan(plan) == moveit::core::MoveItErrorCode::SUCCESS) {
    RCLCPP_INFO(node->get_logger(), "Plan found, executing");
    group.execute(plan);
  } else {
    RCLCPP_ERROR(node->get_logger(), "Planning failed");
  }

  rclcpp::shutdown();
  spinner.join();
  return 0;
}
