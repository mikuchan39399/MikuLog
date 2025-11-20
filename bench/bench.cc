#include "MikuLog.h"


void bench(const std::string& logger_name, size_t thr_count, size_t msg_count, size_t msg_len)
{
    // 1.获取日志器
    mikulog::Logger::ptr logger = mikulog::getLogger(logger_name);
    if(logger.get() == nullptr) return;

    // 2.组织指定长度日志消息
    std::string msg(msg_len - 1, 'A'); //少一个字节是为了给末尾插一个换行符

    // 3.创建指定数量线程
    std::vector<std::thread> threads;
    size_t msg_per_thr = msg_count / thr_count;
    for(int i = 0; i < thr_count; i++)
    {
        threads.emplace_back([&, i](){
            auto start = std::chrono::high_resolution_clock::now();
            for(int j = 0; j < msg_per_thr; j++)
            {
                FATAL(logger, "%s", msg.c_str());
            }
        });
    }
}