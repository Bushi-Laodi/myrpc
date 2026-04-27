#include "Mrpcprovider.h"
#include <iostream>
#include "Mrpcapplication.h"


void Mrpcprovider::NotifyService(google::protobuf::Service* service){
    ServiceInfo service_info;
    const google::protobuf::ServiceDescriptor* psd = service->GetDescriptor();
    std::string service_name = psd->name();
    int method_count = psd->method_count();
    for(int i = 0; i < method_count; ++i){
        const google::protobuf::MethodDescriptor* msd = psd->method(i);
        std::string method_name = msd->name();
        service_info.m_methodMap.insert({method_name, msd});
    }
    m_serviceMap.insert({service_name, service_info});
}
Mrpcprovider::~Mrpcprovider(){
    std::cout << "Mrpcprovider析构函数被调用" << std::endl;
    event_loop.quit();
}
    // 启动rpc服务节点，开始提供rpc远程网络调用服务
void Mrpcprovider::Run(){
    std::string ip = Mrpcapplication::GetInstance().GetConfig().Load("ip");
    uint16_t port = atoi(Mrpcapplication::GetInstance().GetConfig().Load("port").c_str());
    muduo::net::InetAddress address(ip, port);
    muduo::net::TcpServer server(&event_loop, address, "Mrpcprovider");
    server.setConnectionCallback(std::bind(&Mrpcprovider::OnConnection, this, std::placeholders::_1));
    server.setMessageCallback(std::bind(&Mrpcprovider::OnMessage, this, std::placeholders::_1, std::placeholders::_2, std:: placeholders::_3));
    server.setThreadNum(4);

    //zookeeper注册服务信息



    server.start();
    event_loop.loop();
}

void Mrpcprovider::OnConnection(const muduo::net::TcpConnectionPtr& conn){
    if(conn->connected()){
        std::cout << "新的连接到来: " << conn->peerAddress().toIpPort() << std::endl;
    }else{  
        std::cout << "连接断开: " << conn->peerAddress().toIpPort() << std::endl;
        conn->shutdown();
    }
}
void Mrpcprovider::OnMessage(const muduo::net::TcpConnectionPtr& conn, muduo::net::Buffer* buffer, muduo::Timestamp receiveTime){
    while(buffer->readableBytes() >= 4){
        // 先获取前四个字节，这四个字节是用来描述整体的请求信息的长度的
        uint32_t total_size = 0;
        std::memcpy(&total_size, buffer->peek(), 4);//拷贝前四个字节的数据
        total_size = ntohl(total_size);//转换为主机字节序
        // 判断数据是否完整
        if(buffer->readableBytes() < 4 + total_size){
            break;
        }
        buffer->retrieve(4);//去掉前四个字节

        // 获取请求头的大小四个字节
        const char* data_ptr = buffer->peek();
        uint32_t header_size = 0;
        std::memcpy(&header_size, data_ptr, 4);
        header_size = ntohl(header_size);
        buffer->retrieve(4);

        // 读取Rpcheader信息
        std::string header_str(buffer->peek(), header_size);
        buffer->retrieve(header_size);
        Mrpc::RpcHeader rpc_header;
        if(!rpc_header.ParseFromString(header_str)){
            std::cout << "解析rpc_header失败" << std::endl;
            return;
        }

    }
}
void Mrpcprovider::SendRpcResponse(const muduo::net::TcpConnectionPtr& conn, const std::string& response_str){

}