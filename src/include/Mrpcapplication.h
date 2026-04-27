#pragma once
#include <google/protobuf/service.h>
#include "Mrpccontroller.h"
#include "Mrpcconfig.h"
#include "UserService.h"    

class Mrpcapplication
{
private:
    /* data */
public:
    static void Init(int argc, char** argv);//解析命令行参数，加载配置文件等
    static Mrpcconfig& GetConfig();//获取配置信息对象
    static void DeleteInstance();//销毁单例对象
    static Mrpcapplication& GetInstance();//获取单例对象
private:
    static Mrpcapplication* m_instance;//单例对象指针
    static Mrpcconfig m_config;//配置信息对象
    static std::mutex m_mutex;//互斥锁，保护单例对象的创建过程
    Mrpcapplication(/* args */){}
    ~Mrpcapplication(){}
    Mrpcapplication(const Mrpcapplication&) = delete;//禁止拷贝构造函数
    Mrpcapplication& operator=(const Mrpcapplication&) = delete;//禁止赋值运算符
};

