
#pragma once
#include "user.pb.h"


class UserService : public Muser::UserServiceRpc
{
private:
    /* data */
public:
    /*
    重写基类函数的Login方法，使用protobuf协议传输数据，供RPC调用，
    参数分别是RPC控制器、请求对象、响应对象和回调函数指针。
    */
    void Login(::google::protobuf::RpcController* controller,
               const ::Muser::LoginRequest* request,
               ::Muser::LoginResponse* response,
               ::google::protobuf::Closure* done) override;
    bool Login(const std::string& name, const std::string& pwd);
};