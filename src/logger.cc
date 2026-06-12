#include "logger.h"
#include <time.h>
#include <iostream>

// 获取日志单例 
Logger& Logger::GetInstance()
{
    static Logger logger;
    return logger;
}

Logger::Logger()
{
    // 启动专门的写日志线程
    std::thread writeLogTask([&](){
        for (;;) 
        {
            // 获取当前的日期，然后取日志信息，写入相应的日志文件中 a+
            time_t now = time(nullptr);
            tm *mowtm = localtime(&now);

            char file_name[128];
            sprintf(file_name, "%d-%d-%d-log.txt", mowtm->tm_year + 1900, mowtm->tm_mon + 1, mowtm->tm_mday);

            FILE *pf = fopen(file_name, "a+");
            if (pf == nullptr)
            {
                std::cout << "logger file : " << file_name << " open error!" << std::endl;
                exit(EXIT_FAILURE);
            }

            std::string msg = m_lckQue.Pop();

            char time_buffer[128] = {0};
            sprintf(time_buffer, "%d:%d:%d => ", mowtm->tm_hour, mowtm->tm_min, mowtm->tm_sec); 
            msg.insert(0, time_buffer);
            msg.append("\n");

            fputs(msg.c_str(), pf);
            fclose(pf);
        }
    });

    // 设置分离线程，守护线程
    writeLogTask.detach();
}

// 设置日志级别
void Logger::SetLogLevel(LogLevel level)
{
    m_logleval = level;
}

// 写日志,把日志信息写到缓冲区
void Logger::Log(std::string msg)
{
    m_lckQue.Push(msg);
}




