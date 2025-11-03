#include "udp_node.h"
#include "serial_node.h"
#include <ros/ros.h>
#include <geometry_msgs/Wrench.h>
#include <std_msgs/Float64.h>

// 声明全局发布者
ros::Publisher force_pub;

void WrenchCallback(const geometry_msgs::Wrench::ConstPtr& msg)
{
    // ROS_INFO("%f\r\n",msg->force.z);
    if(msg->force.z < -1100)
    {
        double timer = ros::Time::now().toSec();

        ROS_INFO("%f,%f\r\n",msg->force.z,timer);
        std_msgs::Float64 pub_msg;
        pub_msg.data = timer;
        force_pub.publish(pub_msg);
    }
}

int main(int argc, char **argv)
{
    // 初始化ROS节点。
    ros::init(argc, argv, "mainloop");
    ros::NodeHandle nh;
    
    // 创建一个发布者，用于发布接收到的消息到名为 "/input" 的话题上
    force_pub = nh.advertise<std_msgs::Float64>("input", 10);
    
    // 创建订阅者，订阅geometry_msgs::Wrench类型的消息
    ros::Subscriber sub_ = nh.subscribe("right_wrench", 10, WrenchCallback); // make left right only one callback

    ros::spin();
    return 0;
}