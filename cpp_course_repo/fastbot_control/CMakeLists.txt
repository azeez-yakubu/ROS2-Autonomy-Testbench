cmake_minimum_required(VERSION 3.8)
project(fastbot_control)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)

# Build the class as a library
add_library(fastbot_control src/fastbot_class.cpp)

target_include_directories(fastbot_control PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)

ament_target_dependencies(fastbot_control
  rclcpp sensor_msgs geometry_msgs nav_msgs)

# Install the header and the library
install(DIRECTORY include/ DESTINATION include)

install(TARGETS fastbot_control
  EXPORT export_fastbot_control
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
  INCLUDES DESTINATION include)

# Export so cpp_scripts can find the library, headers, and deps
ament_export_targets(export_fastbot_control HAS_LIBRARY_TARGET)
ament_export_dependencies(rclcpp sensor_msgs geometry_msgs nav_msgs)

ament_package()