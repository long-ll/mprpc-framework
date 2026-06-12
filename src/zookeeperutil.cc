// 【重中之重】实现文件单独包裹ZK C头，解决同步API未定义
#ifdef __cplusplus
extern "C" {
#endif

#ifndef THREADED
#define THREADED // 【关键】开启多线程同步API支持
#endif

#include <zookeeper/zookeeper.h>
#ifdef __cplusplus
}
#endif

#include "zookeeperutil.h"
#include "mprpcapplication.h"
#include <semaphore.h>
#include <iostream>


// 全局的watcher观察器 zkserver给zkcline的通知
void global_watcher(zhandle_t *zh, int type, int state, const char *path, void *watcherCtx)
{ 
    if (type == ZOO_SESSION_EVENT) // 回调的消息类型是和会话相关的消息类型
    {
        if (state == ZOO_CONNECTED_STATE) // zkcline和zkserver连接成功
        {
            sem_t *sem = (sem_t*)zoo_get_context(zh);
            sem_post(sem);
        }
    }
}
ZkCline::ZkCline() : m_zhandle(nullptr)
{ 
}

ZkCline::~ZkCline()
{
    if (m_zhandle != nullptr)
    {
        zookeeper_close(m_zhandle); // 关闭句柄 释放资源
    }
}

// zkcline启动连接zkserver
void ZkCline::Start()
{
    std::string host = MprpcApplication::GetInstance().GetConfig().Load("zookserverip");
    std::string port = MprpcApplication::GetInstance().GetConfig().Load("zookserverport");
    std::string connstr = host + ":" + port;

    /*
    zookeeper_mt: 多线程版本
    zookeeper的API客户端提供了三个线程
    API调用线程
    网络I/O线程 pthread_create poll
    watcher回调线程
    */
    m_zhandle = zookeeper_init(connstr.c_str(), global_watcher, 30000, nullptr, nullptr, 0);
    if (nullptr == m_zhandle)
    {
        std::cout << "zookeeper_init error" << std::endl;
        exit(EXIT_FAILURE);
    }

    sem_t sem;
    sem_init(&sem, 0, 0);
    zoo_set_context(m_zhandle, &sem);
    sem_wait(&sem);
    std::cout << "zookeeper_init success" << std::endl;
}

void ZkCline::Create(const char *path, const char *data, int datalen, int state)
{ 
    char path_buffer[128];
    int bufferlen = sizeof(path_buffer);
    int flag;
    flag = zoo_exists(m_zhandle, path, 0, nullptr);

    if (flag == ZNONODE)
    {
        flag = zoo_create(m_zhandle, path, data, datalen,
                          &ZOO_OPEN_ACL_UNSAFE, state, path_buffer, bufferlen);
        if (flag == ZOK)
        {
            std::cout << "znode create success...path: " << path << std::endl;
        }
        else
        {
            std::cout << "zookeeper_exists error...path: " << path << std::endl;
        }
    }
}

std::string ZkCline::GetData(const char *path)
{ 
    char buffer[64];
    int bufferlen = sizeof(buffer);
    int flag = zoo_get(m_zhandle, path, 0, buffer, &bufferlen, nullptr);
    if (flag == ZOK)
    {
        return buffer;
    }
    else
    {
        std::cout << "zookeeper_get error...path: " << path << std::endl;
        return "";
    }
}