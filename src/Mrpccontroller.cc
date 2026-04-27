#include "Mrpccontroller.h"

Mrpccontroller::Mrpccontroller()
{
    m_false = false;//初始状态
    m_errtext = "";
}

void Mrpccontroller::Reset() {
    m_false = false;//初始状态
    m_errtext = "";
}
bool Mrpccontroller::Failed() const{
    return m_false;
}
std::string Mrpccontroller::ErrorText() const{
    return m_errtext;
}
void Mrpccontroller::SetFailed(const std::string& reason) {
    m_false = true;
    m_errtext = reason;
}
// 以下三个函数是RPC框架要求实现的接口，暂时不需要实现具体功能
bool Mrpccontroller::IsCanceled() const {
    return false;
}
void Mrpccontroller::NotifyOnCancel(::google::protobuf::Closure* callback) {
    
}
void Mrpccontroller::StartCancel() {
    
}