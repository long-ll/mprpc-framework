#pragma once

#include <string>
#include <unordered_map>

//rpcserverip rpcserverport zookeeperip zookeeperport
// 框架读取配置文件的类
class MprpcConfig 
{
public:
    // 负责解析加载配置文件
    void LoadConfigFile(const char *config_file);
    std::string Load(const std::string &key);
private:
    std::unordered_map<std::string, std::string> m_configMap;
    // 去掉字符串前后空格
    void Trim(std::string &src_buf);
};