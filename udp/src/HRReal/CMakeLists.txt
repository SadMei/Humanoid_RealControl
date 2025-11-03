cmake_minimum_required(VERSION 2.8.3)
project(HRReal)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")

find_package(catkin REQUIRED COMPONENTS
        roscpp
        std_msgs
        message_generation
        message_runtime
        serial
        geometry_msgs
)

add_message_files(
        FILES
        forcepub.msg
        positionpub.msg

        HRpubforce.msg
        HRpubpos.msg

        motorstate.msg
        legmotorstate.msg

        HRsensorstate.msg
        HRmotorstate.msg
)

generate_messages(
        DEPENDENCIES
        std_msgs
        geometry_msgs
)

include_directories(
        ${catkin_INCLUDE_DIRS}
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/src
)

catkin_package(
        CATKIN_DEPENDS roscpp std_msgs message_generation message_runtime
#        LIBRARIES HR_msg
)

add_executable(udp_sender_node
        ${PROJECT_SOURCE_DIR}/src/udp_sender_node.cpp
)
target_link_libraries(udp_sender_node
        ${catkin_LIBRARIES}
)
add_dependencies(udp_sender_node
        ${PROJECT_NAME}_generate_messages_cpp
)

add_executable(udp_recver_node
        ${PROJECT_SOURCE_DIR}/src/udp_recver_node.cpp
)
target_link_libraries(udp_recver_node
        ${catkin_LIBRARIES}
)
add_dependencies(udp_recver_node
        ${PROJECT_NAME}_generate_messages_cpp
)

add_executable(serial_node
        ${PROJECT_SOURCE_DIR}/src/serial_node.cpp ${PROJECT_SOURCE_DIR}/src/crc.cpp
)
target_link_libraries(serial_node
        ${catkin_LIBRARIES}
)
add_dependencies(serial_node
        ${PROJECT_NAME}_generate_messages_cpp
)

add_executable(mainloop
        ${PROJECT_SOURCE_DIR}/src/mainloop.cpp
)
target_link_libraries(mainloop
        ${catkin_LIBRARIES}
)
add_dependencies(mainloop
        ${PROJECT_NAME}_generate_messages_cpp
)
