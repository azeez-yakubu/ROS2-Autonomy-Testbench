#ifndef FASTBOT_CLASS_H
#define FASTBOT_CLASS_H

#include <geometry_msgs/msg/twist.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <sensor_msgs/msg/laser_scan.hpp>

#include <rclcpp/rclcpp.hpp>

#include <list>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

class FastbotClass {
private:
  // Internal ROS 2 node
  rclcpp::Node::SharedPtr node_;

  // Internal executor
  std::shared_ptr<rclcpp::executors::SingleThreadedExecutor> executor_;

  // Background thread used to process ROS 2 callbacks
  std::thread executor_thread_;

  // Indicates whether this class initialized ROS 2
  bool owns_rclcpp_;

  // Laser data
  rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr laser_sub_;
  std::vector<float> laser_range_;
  std::string laser_topic_;

  // Velocity data
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr vel_pub_;
  geometry_msgs::msg::Twist vel_msg_;
  std::string vel_topic_;

  // Odometry data
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
  std::string odom_topic_;

  float x_pos_;
  float y_pos_;
  float z_pos_;

  // Protect data shared between callbacks and the user thread
  std::mutex data_mutex_;

  void laser_callback(const sensor_msgs::msg::LaserScan::SharedPtr laser_msg);

  void odom_callback(const nav_msgs::msg::Odometry::SharedPtr odom_msg);

public:
  FastbotClass();
  ~FastbotClass();

  void move();

  void move_forward(int n_secs);

  void move_backwards(int n_secs);

  void turn(const std::string &clock, int n_secs);

  void stop_moving();

  float get_position(int param);

  std::list<float> get_position_full();

  double get_time();

  float get_laser(int index);

  std::vector<float> get_laser_full();
};

#endif