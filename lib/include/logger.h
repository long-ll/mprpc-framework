#pragma once
#include "lockqueue.h"
#include <string>

enum LogLevel 
{
    INFO, // 普通信息
    ERROR,// 错误信息
};

// Mprpc框架提供的日志系统
class Logger 
{
public:
    // 获取日志单例 
    static Logger& GetInstance();
    // 设置日志级别
    void SetLogLevel(LogLevel level);
    // 写日志
    void Log(std::string msg);

private:
    int m_logleval; // 记录日志级别
    LockQueue<std::string> m_lckQue; // 日志缓冲队列

    Logger();
    Logger(const Logger&) = delete;
    Logger(Logger&&) = delete;
};

// 定义宏 LOG_INFO("XXX %d %s", 20, "xxxx")
#define LOG_INFO(logmsgFormat, ...) \
    do { \
        Logger& logger = Logger::GetInstance(); \
        logger.SetLogLevel(INFO); \
        char c[1024] = {0}; \
        snprintf(c, 1024, logmsgFormat, ##__VA_ARGS__); \
        std::string s(c); \
        s.insert(0, "[INFO] "); \
        logger.Log(s); \
    } while(0);

#define LOG_ERR(logmsgFormat, ...) \
    do { \
        Logger& logger = Logger::GetInstance(); \
        logger.SetLogLevel(ERROR); \
        char c[1024] = {0}; \
        snprintf(c, 1024, logmsgFormat, ##__VA_ARGS__); \
        std::string s(c); \
        s.insert(0, "[ERROR] "); \
        logger.Log(s); \
    } while(0);

    // 这里多一空行，文件结束不在宏尾部