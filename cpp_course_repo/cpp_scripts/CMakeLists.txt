cmake_minimum_required(VERSION 3.8)
project(cpp_scripts)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ament_cmake REQUIRED)
find_package(fastbot_control REQUIRED)


set(csname exercise_script1)
add_executable(${csname} src/${csname}.cpp)
ament_target_dependencies(${csname}
  fastbot_control
)


set(csname exercise_script2)
add_executable(${csname} src/${csname}.cpp)
ament_target_dependencies(${csname}
  fastbot_control
)


set(csname exercise_script3)
add_executable(${csname} src/${csname}.cpp)
ament_target_dependencies(${csname}
  fastbot_control
)


set(csname exercise_script4)
add_executable(${csname} src/${csname}.cpp)
ament_target_dependencies(${csname}
  fastbot_control
)


set(csname exercise_script5)
add_executable(${csname} src/${csname}.cpp)
ament_target_dependencies(${csname}
  fastbot_control
)


set(csname exercise_script6)
add_executable(${csname} src/${csname}.cpp)
ament_target_dependencies(${csname}
  fastbot_control
)


install(
  TARGETS
    exercise_script1
    exercise_script2
    exercise_script3
    exercise_script4
    exercise_script5
    exercise_script6
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()