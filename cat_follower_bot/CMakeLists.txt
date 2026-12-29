cmake_minimum_required(VERSION 3.16)
project(cat_follower_bot)

find_package(ament_cmake REQUIRED)

install(
  DIRECTORY config description launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
