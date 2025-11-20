#include "MikuLog.h"
#include <iostream>
#include <chrono>

// 使用命名空间，方便调用
using namespace mikulog;

/**
 * @brief 演示1: 最简单的用法，使用默认的 Root Logger
 * 默认输出到控制台，适合调试
 */
void test_root_logger() {
    std::cout << "=== Test 1: Root Logger (Console) ===\n";
    
    // 宏定义简化了调用，自动抓取文件名和行号
    ROOT_DEBUG("This is a debug message: %d", 100);
    ROOT_INFO("System started at %s", "12:00:00");
    ROOT_WARN("Memory usage is high: %.2f%%", 85.5);
    ROOT_ERROR("Connection failed, retrying...");
    // ROOT_FATAL 会导致程序严重错误，这里暂不演示
    
    std::cout << "-------------------------------------\n\n";
}

/**
 * @brief 演示2: 使用 Builder 构建自定义 Logger
 * 场景：我们需要一个名为 "BusinessLogger" 的日志器
 * 1. 它是异步的（高性能）
 * 2. 它同时输出到控制台 和 文件 (demo.log)
 * 3. 它的格式是自定义的
 */
void test_custom_logger() {
    std::cout << "=== Test 2: Custom Async Logger ===\n";

    // 1. 创建 Builder (局部构建器)
    std::unique_ptr<LoggerBuilder> builder(new LocalLoggerBuilder());

    // 2. 配置 Logger
    builder->buildLoggerName("BusinessLogger");
    builder->buildLoggerLevel(LogLevel::value::DEBUG);
    builder->buildLoggerType(LoggerType::LOGGER_ASYNC); // 开启异步模式
    
    // 3. 自定义格式: [时间] [等级] [线程ID] 消息
    builder->buildFormatter("[%d{%H:%M:%S}] [%p] [T:%t] %m%n");

    // 4. 添加落地策略 (Sink)
    // 策略A: 输出到控制台
    builder->buildSink<StdoutSink>(); 
    // 策略B: 输出到文件
    builder->buildSink<FileSink>("./logs/business.log");

    // 5. 构建对象
    Logger::ptr logger = builder->build();

    // 6. 使用
    // 注意：因为是异步的，控制台输出可能会稍微滞后一点点，这是正常的
    INFO(logger, "Business module initialized.");
    WARN(logger, "User %s login with weak password.", "admin");
    
    // 模拟一些业务逻辑
    for(int i = 0; i < 5; ++i) {
        DEBUG(logger, "Processing item %d...", i);
    }

    // 稍微等待一下异步线程处理完（实际项目中不需要，LoggerManager析构会处理）
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "-------------------------------------\n\n";
}

/**
 * @brief 演示3: 多线程高并发测试
 * 展示异步日志的优势：主线程几乎不阻塞
 */
void test_multi_thread_performance() {
    std::cout << "=== Test 3: Multi-thread Performance ===\n";

    // 构建一个只写文件的异步 Logger，避免控制台刷屏影响测速
    std::unique_ptr<LoggerBuilder> builder(new LocalLoggerBuilder());
    builder->buildLoggerName("PerfLogger");
    builder->buildLoggerType(LoggerType::LOGGER_ASYNC);
    builder->buildSink<FileSink>("./logs/perf.log");
    Logger::ptr logger = builder->build();

    int thread_count = 4;
    int logs_per_thread = 10000; // 每个线程打 1万条
    std::vector<std::thread> threads;

    auto start = std::chrono::high_resolution_clock::now();

    for(int i = 0; i < thread_count; ++i) {
        threads.emplace_back([&, i]() {
            for(int j = 0; j < logs_per_thread; ++j) {
                INFO(logger, "Thread-%d processing data id: %d", i, j);
            }
        });
    }

    for(auto& t : threads) {
        t.join();
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "Total logs: " << (thread_count * logs_per_thread) << "\n";
    std::cout << "Time cost (Frontend push): " << duration.count() << " ms\n";
    std::cout << "Note: This time only includes pushing data to memory buffer.\n";
    std::cout << "The background thread is still writing to disk.\n";
    std::cout << "-------------------------------------\n\n";
}

/**
 * @brief 演示4: 滚动日志 (RollBySize)
 * 限制每个文件 1KB (为了演示效果设得很小)，超过就切分
 */
void test_rolling_log() {
    std::cout << "=== Test 4: Rolling Log (By Size) ===\n";

    std::unique_ptr<LoggerBuilder> builder(new LocalLoggerBuilder());
    builder->buildLoggerName("RollLogger");
    // 设置滚动策略：基础文件名 ./logs/roll-，最大 1024 字节
    builder->buildSink<RollBySizeSink>("./logs/roll-", 1024); 
    Logger::ptr logger = builder->build();

    // 循环写入长字符串，触发滚动
    std::string long_msg(100, 'X'); // 100个字符的字符串
    for(int i = 0; i < 20; ++i) {
        INFO(logger, "Rolling test %d: %s", i, long_msg.c_str());
    }

    std::cout << "Check './logs/' directory, you should see multiple roll-xxx.log files.\n";
    std::cout << "-------------------------------------\n";
}

int main() 
{
    // 确保日志目录存在 (虽然 FileSink 内部会创建，但为了保险)
    mikulog::util::File::createDirectory("./logs/");

    test_root_logger();
    test_custom_logger();
    test_multi_thread_performance();
    test_rolling_log();

    return 0;
}
