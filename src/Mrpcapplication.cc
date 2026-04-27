#include "include/Mrpcapplication.h"
#include <mutex>

Mrpcapplication* Mrpcapplication::m_instance = nullptr;//单例对象指针
Mrpcconfig Mrpcapplication::m_config;//配置信息对象
std::mutex Mrpcapplication::m_mutex;//互斥锁，保护单例对象的创建过程

void Mrpcapplication::Init(int argc, char** argv){
    if(argc < 2){
        std::cout << "格式错误，格式: command -i <配置文件路径>" << std::endl;
        exit(EXIT_FAILURE);
    }
    int o;
    std::string config_file;
    while((o = getopt(argc, argv, "i:")) != -1){
        switch (o) {
            case 'i':
                config_file = optarg;
                break;
            default:
                std::cout << "格式错误，格式: command -i <配置文件路径>" << std::endl;
                exit(EXIT_FAILURE); 
        }
    }
    // 加载配置文件
    m_config.LoadConfigFile(config_file.c_str());
}

Mrpcconfig& Mrpcapplication::GetConfig(){
    return m_config;
}
void Mrpcapplication::DeleteInstance(){
    if(m_instance){
        delete m_instance;
        m_instance = nullptr;
    }
}

Mrpcapplication& Mrpcapplication::GetInstance(){
    std::lock_guard<std::mutex> lock(m_mutex);
    if(m_instance == nullptr){
        m_instance = new Mrpcapplication(); 
        atexit(DeleteInstance); // 注册程序退出时调用DeleteInstance函数，销毁单例对象
    }
    return *m_instance;
}