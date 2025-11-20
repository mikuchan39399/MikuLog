#include "Logger.h"
#include <cstdarg>
#include <sstream>
#include <cassert>

// #ifndef _GNU_SOURCE
// #define _GNU_SOURCE
// #endif


void mikulog::Logger::formatAndLog_(LogLevel::value level, const std::string& filename, size_t line, const std::string& fmt, va_list ap) 
{
    if (level < limit_level_) return;
    // 1. 尝试使用栈缓冲区（速度极快，无 malloc）
    char buffer[2048]; // 2KB 足够应付绝大多数日志
    va_list ap_copy;
    va_copy(ap_copy, ap); // 复制一份 ap，因为 vsnprintf 会消耗它

    // 尝试格式化
    int n = vsnprintf(buffer, sizeof(buffer), fmt.c_str(), ap_copy);
    va_end(ap_copy);

    // 2. 判断结果
    if (n < 0) 
    {   // 格式化失败
        return;
    }

    // 3. 如果栈缓冲区够用 (n < sizeof(buffer))
    if (static_cast<size_t>(n) < sizeof(buffer)) 
    {
        serialize_(level, filename, line, buffer);
    } 
    else 
    {
        // 4. 如果不够用，说明日志超长，才去堆上分配内存
        std::vector<char> heap_buf(n + 1);
        vsnprintf(heap_buf.data(), n + 1, fmt.c_str(), ap);
        serialize_(level, filename, line, heap_buf.data());
    }
}

void mikulog::Logger::debug(const std::string& filename, size_t line, const std::string& fmt, ...) 
{
    va_list ap;
    va_start(ap, fmt);
    formatAndLog_(LogLevel::value::DEBUG, filename, line, fmt, ap);
    va_end(ap);
}

void mikulog::Logger::info(const std::string& filename, size_t line, const std::string& fmt, ...) 
{
    va_list ap;
    va_start(ap, fmt);
    formatAndLog_(LogLevel::value::DEBUG, filename, line, fmt, ap);
    va_end(ap);
}

void mikulog::Logger::warn(const std::string& filename, size_t line, const std::string& fmt, ...) 
{
    va_list ap;
    va_start(ap, fmt);
    formatAndLog_(LogLevel::value::WARN, filename, line, fmt, ap);
    va_end(ap);
}

void mikulog::Logger::error(const std::string& filename, size_t line, const std::string& fmt, ...) 
{
    va_list ap;
    va_start(ap, fmt);
    formatAndLog_(LogLevel::value::ERROR, filename, line, fmt, ap);
    va_end(ap);
}

void mikulog::Logger::fatal(const std::string& filename, size_t line, const std::string& fmt, ...) 
{
    va_list ap;
    va_start(ap, fmt);
    formatAndLog_(LogLevel::value::FATAL, filename, line, fmt, ap);
    va_end(ap);
}

const std::string& mikulog::Logger::getName()
{
    return logger_name_;
}

void mikulog::Logger::serialize_(LogLevel::value level, const std::string& filename, size_t line, const char* res)
{
    LogMsg msg(level, line, filename, logger_name_, res);
    std::stringstream ss;
    formatter_->format(ss, msg);
    log_(ss.str().c_str(), ss.str().size());
}


void mikulog::SyncLogger::log_(const char* data, size_t len)
{
    std::unique_lock<std::mutex> lock(mutex_);
    if(sinks_.empty()) return;
    for(auto& sink : sinks_)
    {
        sink->log(data, len);
    }
}


void mikulog::LoggerBuilder::buildLoggerType(LoggerType type)
{
    logger_type_ = type;
}

void mikulog::LoggerBuilder::buildLoggerName(const std::string& name)
{
    logger_name_ = name;
}

void mikulog::LoggerBuilder::buildLoggerLevel(LogLevel::value level)
{
    limit_level_ = level;
}

void mikulog::LoggerBuilder::buildFormatter(const std::string& pattern)
{
    formatter_ = std::make_shared<Formatter>(pattern);
}

mikulog::Logger::ptr mikulog::LocalLoggerBuilder::build()
{
    if (formatter_.get() == nullptr)
    {
        formatter_ = std::make_shared<Formatter>();
    }
    if(sinks_.empty())
    {
        buildSink<StdoutSink>();
    }
    if(logger_name_.empty())
    {
        logger_name_ = "MikuLog";
    }
    if(logger_type_ == LoggerType::LOGGER_ASYNC)
    {
        return std::make_shared<AsyncLogger>(logger_name_, limit_level_, formatter_, sinks_, looper_type_);
    }
    else return std::make_shared<SyncLogger>(logger_name_, limit_level_, formatter_, sinks_);
}

mikulog::Logger::ptr mikulog::GlobalLoggerBuilder::build()
{
    if (formatter_.get() == nullptr)
    {
        formatter_ = std::make_shared<Formatter>();
    }
    if(sinks_.empty())
    {
        buildSink<StdoutSink>();
    }
    if(logger_name_.empty())
    {
        logger_name_ = "MikuLog";
    }
    Logger::ptr logger;
    if(logger_type_ == LoggerType::LOGGER_ASYNC)
    {
        logger =  std::make_shared<AsyncLogger>(logger_name_, limit_level_, formatter_, sinks_, looper_type_);
    }
    else logger = std::make_shared<SyncLogger>(logger_name_, limit_level_, formatter_, sinks_);
    LoggerManager::getInstance().addLogger(logger);
    return logger;
}


mikulog::AsyncLogger::AsyncLogger(
    const std::string& logger_name, 
    LogLevel::value level, 
    Formatter::ptr& formatter, 
    std::vector<LogSink::ptr>& sinks, 
    AsyncType looper_type) 
    :
    Logger(logger_name, level, formatter, sinks), 
    looper_(std::make_shared<AsyncLooper>([this](Buffer& buf) { this->reallog(buf); }, looper_type))
    {}  //最后这里的reallog还有个this指针


void mikulog::AsyncLogger::log_(const char* data, size_t len)
{
    looper_->push(data, len);
}

void mikulog::AsyncLogger::reallog(Buffer& buf)
{
    if(sinks_.empty()) return;
    for(auto& sink : sinks_)
    {
        sink->log(buf.peek(), buf.readAbleSize());
    }
    buf.moveReader(buf.readAbleSize());
}


mikulog::LoggerManager& mikulog::LoggerManager::getInstance()
{
    static LoggerManager eton; //静态局部变量, 线程安全, 它没有构造完之前其他线程进入就会阻塞
    return eton;
}


void mikulog::LoggerManager::addLogger(Logger::ptr& logger)
{
    //写操作用独占锁
    std::unique_lock<std::shared_mutex> lock(mutex_); 
    if (loggers_.find(logger->getName()) != loggers_.end()) 
    {
        return;
    }
    loggers_.insert(std::make_pair(logger->getName(), logger));
}

bool mikulog::LoggerManager::hasLogger(const std::string& name)
{
    std::shared_lock<std::shared_mutex> lock(mutex_); // 读操作用共享锁守卫
    return loggers_.count(name) > 0;
}

mikulog::Logger::ptr mikulog::LoggerManager::getLogger(const std::string& name)
{
    std::shared_lock<std::shared_mutex> lock(mutex_); // 读操作用共享锁守卫
    auto it = loggers_.find(name);
    if(it == loggers_.end())
    {
        return Logger::ptr();
    }
    return it->second;
}

mikulog::Logger::ptr mikulog::LoggerManager::rootLogger()
{
     std::shared_lock<std::shared_mutex> lock(mutex_); // 读操作用共享锁守卫
    return root_logger_;
}

mikulog::LoggerManager::LoggerManager()
{
    std::unique_ptr<mikulog::LoggerBuilder> builder = std::make_unique<mikulog::LocalLoggerBuilder>();
    builder->buildLoggerName("root");
    root_logger_ = builder->build();
    loggers_.insert(std::make_pair("root", root_logger_));
}