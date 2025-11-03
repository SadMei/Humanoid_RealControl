#include "udp_node.h"

// 将组播发送功能封装成一个类
class UdpSender
{
public:
    // 构造函数
    UdpSender()
    {
        // 从参数服务器获取组播IP和端口，如果未设置则使用默认值
        // 您可以在launch文件中或通过rosparam set来修改这些值
        nh_.param<std::string>("ip", ip, "10.10.10.2");
        nh_.param<int>("port", port, 8888);

        // 初始化组播Socket
        if (!setupSocket())
        {
            // 如果Socket初始化失败，关闭ROS节点
            ros::shutdown();
            return;
        }
        
        // 创建一个ROS订阅者，订阅名为 "input" 的话题 (完整话题名为 /input)
        // 当接收到消息时，调用 this->messageCallback 方法
        // 队列大小设置为10
        sub_ = nh_.subscribe("input", 10, &UdpSender::messageCallback, this);

        ROS_INFO("will send to %s:%d", ip.c_str(), port);
        ROS_INFO("please pub to '%s' std_msgs/Float64", sub_.getTopic().c_str());
    }

    // 析构函数，在对象销毁时被调用
    ~UdpSender()
    {
        // 关闭socket文件描述符，释放资源
        if (socket_fd_ >= 0)
        {
            close(socket_fd_);
            ROS_INFO("Socket Shut Down。");
        }
    }
// 
private:
    // 初始化Socket的网络设置
    bool setupSocket()
    {
        // 创建一个UDP socket (AF_INET: IPv4, SOCK_DGRAM: UDP)
        socket_fd_ = socket(AF_INET, SOCK_DGRAM, 0);
        if (socket_fd_ < 0)
        {
            // 如果创建失败，打印错误信息并返回false
            ROS_ERROR("Create Socket Fail: %s", strerror(errno));
            return false;
        }
 
        // 设置组播目标地址信息
        memset(&addr_, 0, sizeof(addr_));      // 将地址结构体清零
        addr_.sin_family = AF_INET;            // 设置为IPv4协议
        addr_.sin_port = htons(port);          // 设置目标端口号，并转换成网络字节序
        // 将字符串形式的IP地址转换成网络二进制格式
        if (inet_pton(AF_INET, ip.c_str(), &addr_.sin_addr) <= 0)
        {
            ROS_ERROR("Invalid IP Adress: %s", ip.c_str());
            close(socket_fd_);
            socket_fd_ = -1; // 标记为无效
            return false;
        }
        
        return true;
    }

    // ROS话题消息的回调函数
    // void messageCallback(const std_msgs::String::ConstPtr& msg)
    // {
    //     // 从接收到的消息中获取字符串数据
    //     const std::string& data_to_send = msg->data;

    //     // 检查socket是否有效
    //     if (socket_fd_ < 0)
    //     {
    //         ROS_WARN("Socket Invalid");
    //         return;
    //     }
        
    //     // 调用sendto()函数将数据发送到组播地址
    //     ssize_t sent_bytes = sendto(socket_fd_, data_to_send.c_str(), data_to_send.length(), 0,
    //                                 (struct sockaddr *)&addr_, sizeof(addr_));

    //     if (sent_bytes < 0)
    //     {
    //         // 如果发送失败，打印错误日志
    //         ROS_ERROR("sendto() sent fail: %s", strerror(errno));
    //     }
    //     else
    //     {
    //         // 如果发送成功，打印信息日志
    //         ROS_INFO("message sent successful: [%s]", data_to_send.c_str());
    //     }
    // }

    // ROS话题消息的回调函数
    // 修改回调函数签名
    void messageCallback(const std_msgs::Float64::ConstPtr& msg)
    {
        // double angle = msg->data;
        
        // 检查socket是否有效
        if (socket_fd_ < 0)
        {
            ROS_WARN("Socket Invalid");
            return;
        }
        
        // 将double转换为字符串
        // std::string angle_str = std::to_string(angle);
        uint8_t buffer[1024];

        memcpy(buffer,&(msg->data),sizeof(msg->data));
        // ROS_INFO("%d\r\n", sizeof(double));
        // 调用sendto()函数将数据发送到组播地址
        ssize_t sent_bytes = sendto(socket_fd_, buffer, sizeof(double), 0,
                                    (struct sockaddr *)&addr_, sizeof(addr_));

        if (sent_bytes < 0)
        {
            // 如果发送失败，打印错误日志
            ROS_ERROR("sendto() sent fail: %s", strerror(errno));
        }
        else
        {
            // 如果发送成功，打印信息日志
            ROS_INFO("message sent successful: [%f]", msg->data);
        }
    }

    // ROS相关成员变量
    ros::NodeHandle nh_;         // ROS节点句柄，用于与ROS Master通信
    ros::Subscriber sub_;        // ROS订阅者对象

    // Socket相关成员变量
    int socket_fd_;              // Socket文件描述符
    struct sockaddr_in addr_; // 组播地址结构体
    std::string ip;       // 组播IP地址
    int port;             // 组播端口
};


// 主函数
int main(int argc, char **argv)
{
    // 初始化ROS节点，节点名为 "udp_sender_node"
    ros::init(argc, argv, "udp_sender_node");

    // 创建UdpSender类的实例
    UdpSender sender;

    // 进入ROS的消息循环，等待回调函数被触发
    // 当节点被关闭时(例如按下Ctrl+C)，spin()会退出
    ros::spin();

    return 0;
}