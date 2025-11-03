#include "udp_node.h"
// 将组播接收功能封装成一个类
class UdpReceiver
{
public:
    // 构造函数
    UdpReceiver()
    {
        // 从ROS参数服务器获取参数，如果未设置则使用默认值。
        // 您可以在launch文件中覆盖这些参数。
        nh_.param<std::string>("ip", ip, "10.10.10.3");
        nh_.param<int>("port", port, 8888);

        // 创建一个发布者，用于发布接收到的消息到名为 "/output" 的话题上
        pub_ = nh_.advertise<std_msgs::Float64>("output", 10);

        // 初始化Socket，如果失败则关闭节点。
        if (!setupSocket())
        {
            ros::shutdown();
        }
    }

    // 析构函数：在对象销毁时，干净地关闭socket。
    ~UdpReceiver()
    {
        if (socket_fd_ >= 0)
        {
            close(socket_fd_);
            ROS_INFO("Socket Shut Down");
        }
    }

    // 主循环，用于接收数据并发布为ROS话题。
    void spin()
    {
        uint8_t buffer[1024]; // 用于存储接收数据的缓冲区。
        ROS_INFO("Listening from %s:%d...", ip.c_str(), port);

        while (ros::ok())
        {
            // 使用select()来等待数据，避免recvfrom()无限期阻塞导致无法响应Ctrl+C。
            fd_set read_fds;
            FD_ZERO(&read_fds);
            FD_SET(socket_fd_, &read_fds);

            // 设置1秒的超时。
            struct timeval tv;
            tv.tv_sec = 1;
            tv.tv_usec = 0;

            int rv = select(socket_fd_ + 1, &read_fds, NULL, NULL, &tv);

            if (rv < 0)
            {
                ROS_ERROR("select() Error: %s", strerror(errno));
            }
            else if (rv > 0 && FD_ISSET(socket_fd_, &read_fds))
            {
                // 数据已准备好，现在可以接收。
                ssize_t n_bytes = recvfrom(socket_fd_, buffer, sizeof(buffer) - 1, 0, NULL, NULL);

                if (n_bytes < 0)
                {
                    ROS_ERROR("recvfrom() Fail: %s", strerror(errno));
                }
                else if(n_bytes >= 8)
                {
                    // 添加字符串结束符，确保数据是有效的C风格字符串。
                    // buffer[n_bytes] = '\0';
                
                    double received_value;
                    memcpy(&received_value,buffer,8);
                    // ROS_INFO("%f\r\n",received_value);
                    // 创建ROS消息并发布。
                    std_msgs::Float64 msg;
                    msg.data = ros::Time::now().toSec() - received_value;
                    if(msg.data <= 0.002)
                    {
                        pub_.publish(msg);
                    }
            
                    // 使用DEBUG级别日志，避免在正常运行时刷屏。
                    ROS_DEBUG("Recieved and published: %f", msg.data);
                }
            }
            // 如果 rv == 0，表示超时，循环将继续，并检查 ros::ok()。
            
            // 处理ROS的回调函数队列。
            ros::spinOnce();
        }
    }

private:
    // 初始化Socket的网络设置
    bool setupSocket()
    {
        // 创建一个UDP socket。
        socket_fd_ = socket(AF_INET, SOCK_DGRAM, 0);
        if (socket_fd_ < 0)
        {
            ROS_ERROR("creat socket fail: %s", strerror(errno));
            return false;
        }

        // 允许其他socket绑定到相同的地址和端口，这对于组播接收是必要的。
        // int reuse = 1;
        // if (setsockopt(socket_fd_, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0)
        // {
        //     ROS_ERROR("setsockopt(SO_REUSEADDR) fail: %s", strerror(errno));
        //     close(socket_fd_);
        //     return false;
        // }

        // 设置要绑定的本地地址。
        struct sockaddr_in local_addr;
        memset(&local_addr, 0, sizeof(local_addr));
        local_addr.sin_family = AF_INET;
        // local_addr.sin_addr.s_addr = htonl(INADDR_ANY); 
        // 使用特定的IP地址而不是INADDR_ANY
        if (inet_pton(AF_INET, ip.c_str(), &local_addr.sin_addr) <= 0)
        {
            ROS_ERROR("invalid IP address: %s", ip.c_str());
            close(socket_fd_);
            return false;
        }
        local_addr.sin_port = htons(port);       

        // 将socket绑定到本地地址。
        if (bind(socket_fd_, (struct sockaddr *)&local_addr, sizeof(local_addr)) < 0)
        {
            ROS_ERROR("bind socket fail: %s", strerror(errno));
            close(socket_fd_);
            return false;
        }

        return true;
    }

    // ROS 成员变量
    ros::NodeHandle nh_;
    ros::Publisher pub_;

    // Socket 成员变量
    int socket_fd_;
    std::string ip;
    int port;
};


int main(int argc, char **argv)
{
    // 初始化ROS节点。
    ros::init(argc, argv, "udp_recver_node");

    // 创建并运行接收器对象。
    UdpReceiver receiver;
    receiver.spin();

    return 0;
}