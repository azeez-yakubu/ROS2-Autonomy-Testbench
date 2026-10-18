#include "fastbot_control/fastbot_class.h"

#include <chrono>
#include <functional>

using namespace std::chrono_literals;

// FastbotClass constructor
FastbotClass::FastbotClass()
    : owns_rclcpp_(false), x_pos_(0.0), y_pos_(0.0), z_pos_(0.0) {

  // Initialize ROS 2 only if it has not already been initialized
  if (!rclcpp::ok()) {
    int argc = 0;
    char **argv = nullptr;

    rclcpp::init(argc, argv);

    owns_rclcpp_ = true;
  }

  // Create executor only after ROS 2 has been initialized
  executor_ = std::make_shared<rclcpp::executors::SingleThreadedExecutor>();

  // Create internal ROS 2 node
  node_ = std::make_shared<rclcpp::Node>("fastbot_class_node");

  // Topics
  laser_topic_ = "/fastbot/scan";
  vel_topic_ = "/fastbot/cmd_vel";
  odom_topic_ = "/fastbot/odom";

  // Laser subscriber
  laser_sub_ = node_->create_subscription<sensor_msgs::msg::LaserScan>(
      laser_topic_, 10,
      std::bind(&FastbotClass::laser_callback, this, std::placeholders::_1));

  // Velocity publisher
  vel_pub_ = node_->create_publisher<geometry_msgs::msg::Twist>(vel_topic_, 10);

  // Odometry subscriber
  odom_sub_ = node_->create_subscription<nav_msgs::msg::Odometry>(
      odom_topic_, 10,
      std::bind(&FastbotClass::odom_callback, this, std::placeholders::_1));

  RCLCPP_INFO(node_->get_logger(), "Initializing FastbotClass...");

  // Add internal node to executor
  executor_->add_node(node_);

  // Run executor in the background
  executor_thread_ = std::thread([this]() { executor_->spin(); });

  // Give ROS some time to discover publishers/subscribers
  std::this_thread::sleep_for(2s);
}

// FastbotClass destructor
FastbotClass::~FastbotClass() {

  stop_moving();

  // Stop executor
  if (executor_) {
    executor_->cancel();
  }

  // Wait for executor thread to finish
  if (executor_thread_.joinable()) {
    executor_thread_.join();
  }

  // Remove node from executor
  if (executor_ && node_) {
    executor_->remove_node(node_);
  }

  // Only shut ROS 2 down if this class initialized it
  if (owns_rclcpp_ && rclcpp::ok()) {
    rclcpp::shutdown();
  }
}

// Laser callback
void FastbotClass::laser_callback(
    const sensor_msgs::msg::LaserScan::SharedPtr laser_msg) {

  std::lock_guard<std::mutex> lock(data_mutex_);

  laser_range_ = laser_msg->ranges;
}

// Odometry callback
void FastbotClass::odom_callback(
    const nav_msgs::msg::Odometry::SharedPtr odom_msg) {

  std::lock_guard<std::mutex> lock(data_mutex_);

  x_pos_ = odom_msg->pose.pose.position.x;
  y_pos_ = odom_msg->pose.pose.position.y;
  z_pos_ = odom_msg->pose.pose.position.z;
}

// Move forward for 2 seconds
void FastbotClass::move() {

  rclcpp::Rate rate(10.0);

  rclcpp::Time start_time = node_->now();

  rclcpp::Duration timeout = rclcpp::Duration::from_seconds(2.0);

  while (rclcpp::ok() && node_->now() - start_time < timeout) {

    vel_msg_.linear.x = 0.5;
    vel_msg_.angular.z = 0.0;

    vel_pub_->publish(vel_msg_);

    rate.sleep();
  }

  stop_moving();
}

// Move forward
void FastbotClass::move_forward(int n_secs) {

  rclcpp::Rate rate(10.0);

  rclcpp::Time start_time = node_->now();

  rclcpp::Duration timeout =
      rclcpp::Duration::from_seconds(static_cast<double>(n_secs));

  while (rclcpp::ok() && node_->now() - start_time < timeout) {

    RCLCPP_INFO(node_->get_logger(), "Moving forward...");

    vel_msg_.linear.x = 0.4;
    vel_msg_.angular.z = 0.0;

    vel_pub_->publish(vel_msg_);

    rate.sleep();
  }

  stop_moving();
}

// Move backwards
void FastbotClass::move_backwards(int n_secs) {

  rclcpp::Rate rate(10.0);

  rclcpp::Time start_time = node_->now();

  rclcpp::Duration timeout =
      rclcpp::Duration::from_seconds(static_cast<double>(n_secs));

  while (rclcpp::ok() && node_->now() - start_time < timeout) {

    RCLCPP_INFO(node_->get_logger(), "Moving backwards...");

    vel_msg_.linear.x = -0.5;
    vel_msg_.angular.z = 0.0;

    vel_pub_->publish(vel_msg_);

    rate.sleep();
  }

  stop_moving();
}

// Turn robot
void FastbotClass::turn(const std::string &clock, int n_secs) {

  rclcpp::Rate rate(10.0);

  rclcpp::Time start_time = node_->now();

  rclcpp::Duration timeout =
      rclcpp::Duration::from_seconds(static_cast<double>(n_secs));

  double angular_velocity = 0.0;

  if (clock == "clockwise") {

    RCLCPP_INFO(node_->get_logger(), "Turning clockwise...");

    angular_velocity = -2.5;

  } else if (clock == "counterclockwise") {

    RCLCPP_INFO(node_->get_logger(), "Turning counterclockwise...");

    angular_velocity = 2.5;

  } else {

    RCLCPP_WARN(node_->get_logger(), "Invalid turn direction: %s",
                clock.c_str());

    return;
  }

  while (rclcpp::ok() && node_->now() - start_time < timeout) {

    // Keep original ROS 1 behavior:
    // move forward while turning
    vel_msg_.linear.x = 0.5;
    vel_msg_.angular.z = angular_velocity;

    vel_pub_->publish(vel_msg_);

    rate.sleep();
  }

  stop_moving();
}

// Stop robot
void FastbotClass::stop_moving() {

  if (!vel_pub_ || !node_) {
    return;
  }

  RCLCPP_INFO(node_->get_logger(), "Stopping the robot...");

  vel_msg_.linear.x = 0.0;
  vel_msg_.angular.z = 0.0;

  vel_pub_->publish(vel_msg_);
}

// Get one position coordinate
float FastbotClass::get_position(int param) {

  std::lock_guard<std::mutex> lock(data_mutex_);

  if (param == 1) {
    return x_pos_;
  }

  if (param == 2) {
    return y_pos_;
  }

  if (param == 3) {
    return z_pos_;
  }

  return 0.0;
}

// Get complete XYZ position
std::list<float> FastbotClass::get_position_full() {

  std::lock_guard<std::mutex> lock(data_mutex_);

  return {x_pos_, y_pos_, z_pos_};
}

// Get current ROS time
double FastbotClass::get_time() { return node_->now().seconds(); }

// Get one laser reading
float FastbotClass::get_laser(int index) {

  std::lock_guard<std::mutex> lock(data_mutex_);

  if (index < 0 || static_cast<std::size_t>(index) >= laser_range_.size()) {

    RCLCPP_WARN(node_->get_logger(), "Laser index %d is out of range.", index);

    return 0.0;
  }

  return laser_range_[index];
}

// Get complete laser scan
std::vector<float> FastbotClass::get_laser_full() {

  std::lock_guard<std::mutex> lock(data_mutex_);

  return laser_range_;
}