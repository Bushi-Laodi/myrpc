#include "iostream"
#include "string"
#include "UserService.h"

void UserService::Login(::google::protobuf::RpcController* controller,
                        const ::Muser::LoginRequest* request,
                        ::Muser::LoginResponse* response,
                        ::google::protobuf::Closure* done)
{
    // 解析请求对象，获取用户名和密码
    std::string name = request->name();
    std::string pwd = request->pwd();

    // 调用本地的登录函数，验证用户名和密码
    bool login_result = Login(name, pwd); 

    Muser::ResultCode* code = response->mutable_result();
    code->set_errcode(login_result ? 0 : 1); // 0表示成功，1表示失败
    code->set_errmsg(login_result ? "Login successful" : "Invalid username or password");
    response->set_success(login_result); // 设置登录结果

    // 调用回调函数，通知RPC框架完成请求处理
    done->Run();
}

bool UserService::Login(const std::string& name, const std::string& pwd)
{
    
    // 这里可以添加实际的登录逻辑，例如查询数据库验证用户名和密码
    // 目前为了演示，简单地判断用户名和密码是否匹配
    if (name == "admin" && pwd == "123456") {
        std::cout << "Login success for name: " << name << " and pwd: " << pwd << std::endl;
        return true; // 登录成功
    }
    std::cout << "Login failed for name: " << name << " and pwd: " << pwd << std::endl;
    return false; // 登录失败
}