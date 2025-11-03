#include "udp_node.h"
#include "serial_node.h"
#include <ros/ros.h>
#include <geometry_msgs/Wrench.h>
#include <std_msgs/Float64.h>

// 声明全局发布者
ros::Publisher force_out;
ros::Publisher pos_out;

int main(int argc, char **argv)
{
    // 初始化ROS节点。
    ros::init(argc, argv, "mainloop");
    ros::NodeHandle nh;
    
    // 创建一个发布者，用于发布接收到的消息到名为 "/position_out" 的话题上
    pos_out = nh.advertise<HR_msg::HRpubpos>("position_out", 1);

	// 创建一个发布者，用于发布接收到的消息到名为 "/force_out" 的话题上
	force_out = nh.advertise<HR_msg::HRpubforce>("force_out", 1);

    // 创建订阅者
    ros::Subscriber Sensor_state_sub = nh.subscribe("Sensor_state", 1, SensorStateCallback);

	// 创建订阅者
	ros::Subscriber Motor_state_sub = nh.subscribe("Motor_state", 1, MotorStateCallback);

    ros::spin();
    return 0;
}