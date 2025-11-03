#include "serial_node.h"
// #include <sstream> // 用于构建调试字符串

/**
 * @brief 构造函数：初始化参数、发布者和串口
 */
serial_node::serial_node() : nh_(), private_nh_("~")
{
	// 从参数服务器获取串口配置
	private_nh_.param("port", port_name_, std::string("/dev/ttyACM0"));
	private_nh_.param("baud", baud_rate_, 115200);

	// 初始化发布者
	pub_left_wrench_ = nh_.advertise<geometry_msgs::Wrench>("left_wrench", 10);
	pub_right_wrench_ = nh_.advertise<geometry_msgs::Wrench>("right_wrench", 10);
//	pub_debug_string_ = nh_.advertise<std_msgs::String>("serial_debug", 10);

	// 尝试初始化和打开串口
	try
	{
		serial_port_.setPort(port_name_);
		serial_port_.setBaudrate(baud_rate_);
		// 设置超时
		serial::Timeout timeout = serial::Timeout::simpleTimeout(1000); // 1000ms
		serial_port_.setTimeout(timeout);
		serial_port_.open();
	}
	catch (serial::IOException& e)
	{
		ROS_ERROR_STREAM("open serialport fail:" << port_name_ << ":" << e.what());
		ros::shutdown(); // 打开失败，关闭节点
	}

	if (serial_port_.isOpen())
	{
		ROS_INFO_STREAM("serialport opened:" << port_name_ << ",baudrate:" << baud_rate_);
	}
}

/**
 * @brief 析构函数：关闭串口
 */
serial_node::~serial_node()
{
	if (serial_port_.isOpen())
	{
		serial_port_.close();
		ROS_INFO("serial shut down");
	}
}

/**
 * @brief 节点主循环
 */
void serial_node::run()
{
	// 设置一个高频率的循环来检查串口数据
	ros::Rate loop_rate(1000); // 1000 Hz

	while (ros::ok())
	{
		read_data_and_publish(); // 读取和处理数据
		ros::spinOnce();         // 处理 ROS 回调
		loop_rate.sleep();       // 保持循环频率
	}
}

/**
 * @brief 从串口读取和处理数据的函数
 */
void serial_node::read_data_and_publish()
{
	// 检查有多少字节可用
	size_t bytes_available = serial_port_.available();
	if (bytes_available == 0)
	{
		return; // 没有数据，直接返回
	}
	else
	{
		serial_port_.read(rx_buffer_, bytes_available);
		if (Verify_CRC16_Check_Sum(rx_buffer_, sizeof(ReceivePacket)))
		{
			SensorPacket = fromVector(rx_buffer_);//校验成功
		}
	}
	// ROS_INFO("%f\r\n",SensorPacket.Rfz);

	//publishWrenchRight
	geometry_msgs::Wrench WrenchRight,WrenchLeft;

	WrenchLeft.force.x = SensorPacket.Lfx;
	WrenchLeft.force.y = SensorPacket.Lfy;
	WrenchLeft.force.z = SensorPacket.Lfz;
	WrenchRight.force.x = SensorPacket.Rfx;
	WrenchRight.force.y = SensorPacket.Rfy;
	WrenchRight.force.z = SensorPacket.Rfz;

	pub_left_wrench_.publish(WrenchLeft);
	pub_right_wrench_.publish(WrenchRight);
}

/**
 * @brief Main 函数
 */
int main(int argc, char** argv)
{
	// 初始化ROS节点
	ros::init(argc, argv, "serial_node");

	// 实例化节点类
	serial_node serial;

	// 运行节点主循环
	serial.run();

	return 0;
}