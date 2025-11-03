#ifndef SERIAL_NODE_HPP
#define SERIAL_NODE_HPP

#include <ros/ros.h>
#include <std_msgs/String.h>
#include <geometry_msgs/WrenchStamped.h> // 用于发布力/扭矩数据
#include <serial/serial.h> // ROS 串口库
#include "crc.h"
#include "packet.hpp"

// 推荐使用类来封装 ROS 节点逻辑
class serial_node
{
 public:
	/**
	 * @brief 构造函数
	 */
	serial_node();

	/**
	 * @brief 析构函数
	 */
	~serial_node();

	/**
	 * @brief 节点主循环
	 */
	void run();

	ReceivePacket SensorPacket;

 private:
	/**
	 * @brief 从串口读取和处理数据的回调函数
	 */
	void read_data_and_publish();

	// ROS 句柄
	ros::NodeHandle nh_;
	ros::NodeHandle private_nh_; // 用于获取私有参数

	// ROS 发布者
	ros::Publisher pub_left_wrench_;
	ros::Publisher pub_right_wrench_;
//	ros::Publisher pub_debug_string_; // 用于发布调试字符串

	// 串口对象
	serial::Serial serial_port_;

	// 串口参数
	std::string port_name_;
	int baud_rate_;

	// 接收缓冲区
	uint8_t rx_buffer_[sizeof(ReceivePacket)];

//	uint32_t buffer_index_;
//	enum State {
//		WAITING_FOR_HEADER,
//		READING_DATA
//	} state_;
};

#endif // SERIAL_NODE_HPP