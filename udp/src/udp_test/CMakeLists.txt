cmake_minimum_required(VERSION 2.8.3)
project(udp_test)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")

find_package(catkin REQUIRED COMPONENTS
  roscpp
  std_msgs
  message_generation
  serial
)

include_directories(
  ${catkin_INCLUDE_DIRS}
  ${PROJECT_SOURCE_DIR}/include
  ${PROJECT_SOURCE_DIR}/src
)

catkin_package(
  CATKIN_DEPENDS roscpp std_msgs message_generation message_runtime
)

add_executable(udp_sender_node
  ${PROJECT_SOURCE_DIR}/src/udp_sender_node.cpp
)

target_link_libraries(udp_sender_node
  ${catkin_LIBRARIES}
)

add_executable(udp_recver_node
  ${PROJECT_SOURCE_DIR}/src/udp_recver_node.cpp
)

target_link_libraries(udp_recver_node
  ${catkin_LIBRARIES}
)

add_executable(serial_node
  ${PROJECT_SOURCE_DIR}/src/serial_node.cpp   ${PROJECT_SOURCE_DIR}/src/crc.cpp
)

target_link_libraries(serial_node
  ${catkin_LIBRARIES}
)

add_executable(mainloop
  ${PROJECT_SOURCE_DIR}/src/mainloop.cpp
)

target_link_libraries(mainloop
  ${catkin_LIBRARIES}
)
