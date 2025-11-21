#include "MikuLog.h"

void bench(const std::string& logger_name, size_t thr_count, size_t msg_count, size_t msg_len)
{
    // 1.获取日志器
    mikulog::Logger::ptr logger = mikulog::getLogger(logger_name);
    if(logger.get() == nullptr) return;

    std::cout << "测试日志: " << msg_count << " 条, 总大小: " << (msg_count * msg_len) / 1024 << "KB\n";
    // 2.组织指定长度日志消息
    std::string msg(msg_len - 1, 'A'); //少一个字节是为了给末尾插一个换行符

    // 3.创建指定数量线程
    std::vector<std::thread> threads;
    std::vector<double> cost_array(thr_count);
    size_t msg_per_thr = msg_count / thr_count; //输出的日志数量 = 总日志数量 / 线程数量
    for(size_t i = 0; i < thr_count; i++)
    {
        threads.emplace_back([&, i](){
            // 4.线程函数内部开始计时
            auto start = std::chrono::high_resolution_clock::now();
            // 5.开始循环写日志
            for(size_t j = 0; j < msg_per_thr; j++)
            {
                FATAL(logger, "%s", msg.c_str());
            }
            // 6.线程函数内部结束计时
            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> cost = end - start;
            cost_array[i] = cost.count();
            std::cout << "\t线程" << i << ": " << "\t输出日志数量:" << msg_per_thr << ", 耗时:" << cost.count() << "s\n";
        });
    }
    for(size_t i = 0; i < thr_count; i++)
    {
        threads[i].join();
    }
    double max_cost = cost_array[0];
    // 7. 计算总耗时
    for(int i = 0; i < thr_count; i++)
    {
        max_cost = max_cost < cost_array[i] ? cost_array[i] : max_cost;
    }

    size_t msg_per_sec = msg_count / max_cost;
    size_t size_per_sec = (msg_count * msg_len) / (max_cost * 1024);
    // 8. 输出打印
    std::cout << "\t总耗时: " << max_cost << "s\n";
    std::cout << "\t每秒输出日志数量: " << msg_per_sec << "条\n";
    std::cout << "\t每秒输出日志大小: " << size_per_sec << "KB\n";
}


void sync_bench()
{
    std::unique_ptr<mikulog::LoggerBuilder> builder(new mikulog::GlobalLoggerBuilder());
    builder->buildLoggerName("sync_logger");
    builder->buildFormatter("%m%n");
    builder->buildLoggerType(mikulog::LoggerType::LOGGER_SYNC);
    builder->buildSink<mikulog::FileSink>("./logfile/sync.log");
    builder->build();
    bench("sync_logger", 1, 1000000, 100);
}


void async_bench()
{
    std::unique_ptr<mikulog::LoggerBuilder> builder(new mikulog::GlobalLoggerBuilder());
    builder->buildLoggerName("async_logger");
    builder->buildFormatter("%m%n");
    builder->buildLoggerType(mikulog::LoggerType::LOGGER_ASYNC);
    builder->buildEnableUnsafeAsync();
    builder->buildSink<mikulog::FileSink>("./logfile/sync.log");
    builder->build();
    bench("async_logger", 3, 1000000, 100);
}


int main()
{
    async_bench();
    return 0;
}