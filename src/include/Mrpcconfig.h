#pragma once
#include <unordered_map>
#include <string>

class Mrpcconfig
{
private:
    /* data */
public:
    Mrpcconfig(/* args */){};
    ~Mrpcconfig(){};

    void LoadConfigFile(const char* config_file);

    std::string Load(const std::string& key);//查找对应的value值

private:
    std::unordered_map<std::string, std::string> m_configMap;//存储配置信息的map容器
    void Trim(std::string& src_buf);//去掉字符串两边的空格
};

