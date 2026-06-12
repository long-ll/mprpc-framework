#pragma once

// 兼容C库符号，必须整块放在所有include最前面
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

#include <semaphore.h>
#include <string>

// 封装的zk客户端类
class ZkCline
{
public:
    ZkCline();
    ~ZkCline();
    // zkcline启动连接zkserver
    void Start();
    // 在zkserverver上创建节点
    void Create(const char *path, const char *data, int datalen, int state=0);
    // 根据参数指定的znode节点路径，或者znode节点的值
    std::string GetData(const char *path);

private:
    // zk的客户端句柄
    zhandle_t *m_zhandle;
};