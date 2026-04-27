#include "Mrpcconfig.h"
#include "memory"



void Mrpcconfig::LoadConfigFile(const char* config_file){
    std::unique_ptr<FILE, decltype(&fclose)> fp(fopen(config_file, "r"), &fclose);
    if(fp == NULL){
        exit(EXIT_FAILURE);
    }

    char buf[1024];
    while(fgets(buf, sizeof(buf), fp.get()) != NULL){
        std::string str_buf(buf);//将读取到的字符串转换为C++的string对象
        Trim(str_buf);//去掉字符串两边的空格
        if(str_buf.empty() || str_buf[0] == '#')
            continue;
        int index = str_buf.find('=');//找到=的位置，分割键和值
        if(index == -1)
            continue; 
        std::string key = str_buf.substr(0, index);
        Trim(key);

        int endindex = str_buf.find('\n', index);//找到换行符的位置，获取值的字符串
        std::string value = str_buf.substr(index + 1, endindex - index - 1);
        Trim(value);

        m_configMap.insert({key, value});//将键值对插入到map容器中
    }
}

std::string Mrpcconfig::Load(const std::string& key){
    auto it = m_configMap.find(key);
    if(it == m_configMap.end()){
        return "";
    }
    return it->second;
}

void Mrpcconfig::Trim(std::string& src_buf){
    int index = src_buf.find_first_not_of(' ');//第一个非空字符
    if(index != -1){
        src_buf.substr(index);
    }
    index = src_buf.find_last_not_of(' ');//最后一个非空字符
    if(index != -1){
        src_buf.substr(0, index + 1);
    }
}