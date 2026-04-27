#pragma once
#include <google/protobuf/service.h>
#include <string>

class Mrpccontroller : public ::google::protobuf::RpcController
{
private:
    bool m_false;           //RPC执行过程中的状态
    std::string m_errtext;  //RPC执行过程中的错误信息
public:
    Mrpccontroller(/* args */);
    void Reset() override;
    bool Failed() const override;
    std::string ErrorText() const override;
    void SetFailed(const std::string& reason) override;

    void StartCancel() override;
    bool IsCanceled() const override;
    void NotifyOnCancel(::google::protobuf::Closure* callback) override;
};
