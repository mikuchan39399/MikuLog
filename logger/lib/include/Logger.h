#pragma once
#include "Util.h"
#include "LogLevel.h"
#include "LogFormatter.h"
#include "LogSink.h"
#include <atomic>
#include <mutex>
#include <shared_mutex>
#include "Looper.h"
#include <unordered_map>

namespace mikulog
{
    class Logger
    {
        public:
            /**
             * @brief Logger基类共享指针
             */
            using ptr = std::shared_ptr<Logger>;
            virtual ~Logger() = default;
            /**
             * @brief Logger基类构造函数
             * @param logger_name 本Logger的日志器名
             * @param level 本Logger对象的限制输出日志等级
             * @param formatter 一个格式化对象指针
             * @param sinks LogSink落地基类指针序列
             */
            Logger(const std::string& logger_name, 
                LogLevel::value level, 
                Formatter::ptr& formatter, 
                std::vector<LogSink::ptr>& sinks)
                :
                logger_name_(logger_name), 
                limit_level_(level), 
                formatter_(formatter), 
                sinks_(sinks.begin(), sinks.end())
                {}
            /**
             * @brief 这些函数完成构造日志消息对象过程并进行格式化，得到格式化后的日志消息字符串，然后落地输出
             * @param filename - 完整文件名
             * @param line - 行号
             * @param fmt - 格式化规则字符串 
             * @param ... - 配合格式化的参数列表
             */
            void debug(const std::string& filename, size_t line, const std::string& fmt, ...);
            void info(const std::string& filename, size_t line, const std::string& fmt, ...);
            void warn(const std::string& filename, size_t line, const std::string& fmt, ...);
            void error(const std::string& filename, size_t line, const std::string& fmt, ...);
            void fatal(const std::string& filename, size_t line, const std::string& fmt, ...);
            
            /**
             * @brief 获取日志器的名字
             */
            const std::string& getName();
        protected:
            /**
             * @brief 形成成品消息并调用log_落地日志
             * @param level 本Logger对象的限制输出日志等级
             * @param filename 日志落地的文件名
             * @
             */
            void serialize_(LogLevel::value level, const std::string& filename, size_t line, const char* str);
            /**
             * @brief 抽象接口完成实际的落地输出 -- 不同日志器会有不同的实际落地方式
             * @note 纯虚函数, 实现中加了互斥锁
             */
            virtual void log_(const char* data, size_t len) = 0;
            
            /**
             * @brief // 这是一个辅助函数，专门处理格式化逻辑
             */
            void formatAndLog_(LogLevel::value level, const std::string& filename, size_t line, const std::string& fmt, va_list ap);
        protected:
            std::mutex mutex_; //互斥锁，保证线程安全
            std::string logger_name_; //日志器名
            std::atomic<LogLevel::value> limit_level_; //限制等级，什么等级以上才能输出,原子变量
            Formatter::ptr formatter_; //日志器需要一个格式化类
            std::vector<LogSink::ptr> sinks_; //落地类数组
    };

    /**
     * @brief 同步日志器派生类
     */
    class SyncLogger : public Logger
    {
        public:
            /**
             * @brief 派生类构造函数
             */
            SyncLogger(const std::string& logger_name, 
                LogLevel::value level, 
                Formatter::ptr& formatter, 
                std::vector<LogSink::ptr>& sinks)
                :
                Logger(logger_name, level, formatter, sinks)
                {}

            /**
             * @brief 对Logger中的落地类序列进行遍历调用落地接口
             * @param data c风格落地信息
             * @param len 落地信息长度
             */
        protected:
            void log_(const char* data, size_t len) override;
    };


    class AsyncLogger : public Logger
    {
        public:
            /**
             * @brief 异步日志器派生类的构造函数
             * @param logger_name 日志名
             */
            AsyncLogger(const std::string& logger_name, 
                LogLevel::value level, 
                Formatter::ptr& formatter, 
                std::vector<LogSink::ptr>& sinks, 
                AsyncType looper_type);
            
            /**
             * @brief 这是一个实际落地函数,将缓冲区的数据落地
             * @param buf 目标缓冲区
             */
            void reallog(Buffer& buf);

        protected:
            /**
             * @brief 将数据写入缓冲区
             * @note 只调用looper的模块
             */
            void log_(const char* data, size_t len);
            
        private:
            AsyncLooper::ptr looper_; //异步的业务模块
    };

    /**
     * @brief 同步或异步日志器枚举选项
     */
    enum class LoggerType
    {
        LOGGER_SYNC, 
        LOGGER_ASYNC
    };
    
    /**
     * @brief 用建造者模式来构建日志器
     * @note 这是一个基类
     */
    class LoggerBuilder
    {
        public:
            LoggerBuilder() 
            : 
            looper_type_(AsyncType::ASYNC_SAFE), 
            logger_type_(LoggerType::LOGGER_ASYNC), 
            limit_level_(LogLevel::value::DEBUG)
            {}
            virtual ~LoggerBuilder() = default;
            /**
             * @brief 搭建日志器类型
             * @note 默认为同步日志
             */
            void buildLoggerType(LoggerType type);
            /**
             * @brief 
             */
            void buildEnableUnsafeAsync() { looper_type_ = AsyncType::ASYNC_UNSAFE; }
            /**
             * @brief 搭建日志名
             */
            void buildLoggerName(const std::string& name);
            /**
             * @brief 搭建日志限制等级
             * @note 默认为DEBUG
             */
            void buildLoggerLevel(LogLevel::value level);
            /**
             * @brief 搭建日志格式化对象
             * @note 存在缺省值"[%d{%H:%M:%S}][%t][%c][%f:%l][%p]%T%m%n"
             */
            void buildFormatter(const std::string& pattern = "[%d{%H:%M:%S}][%t][%c][%f:%l][%p]%T%m%n");

            /**
             * @brief 搭建日志落地对象
             * @tparam SinkType 需要搭建的LogSink派生类, 也就是落地类
             * @tparam ...Args 落地类的构造函数所需要的一些参数
             * @param ...args 对可变参数Args的万能引用
             * @note 调用SinkFactory中的通用函数, 所以需要不定参数包和完美转发
             */
            template<typename SinkType, typename ...Args>
            void buildSink(Args&& ...args)
            {
                LogSink::ptr psink = SinkFactory::create<SinkType>(std::forward<Args>(args)...);
                sinks_.push_back(psink);
            }

            virtual Logger::ptr build() = 0;
        protected:
            AsyncType looper_type_; //异步类型，安全阻塞或不安全的无限扩容
            LoggerType logger_type_; //日志器类型，同步或异步
            std::string logger_name_; //日志器名字
            LogLevel::value limit_level_; //日志器限制等级
            Formatter::ptr formatter_; //格式化对象
            std::vector<LogSink::ptr> sinks_; //需要创建的落地对象序列
    };

    /**
     * @brief 局部日志器建造者
     */
    class LocalLoggerBuilder : public LoggerBuilder
    {
        public:
            Logger::ptr build() override;
    };

    /**
     * @brief 全局日志建造者--在局部的基础上新增一个功能, 将日志器添加到单例对象中
     */
    class GlobalLoggerBuilder : public LoggerBuilder
    {
        public:
            Logger::ptr build() override;
    };

    /**
     * @brief 日志管理类
     */
    class LoggerManager
    {
        public:
            /**
             * @brief 单例模式
             * @return 返回全局唯一的日志管理器类
             * @note 懒汉模式
             */
            static LoggerManager& getInstance();
            /**
             * @brief 向管理器中添加日志
             * @param logger 日志基类共享指针
             */
            void addLogger(Logger::ptr& logger);
            /**
             * @brief 向管理器中询问是否已经存在对应名字的日志器
             * @param name 查询的日志器名字
             * @return 结果布尔值
             */
            bool hasLogger(const std::string& name);
            /**
             * @brief 获得对应名字的日志器基类指针
             * @param name 对应日志器名字
             * @return 对应日志器基类共享指针
             * @note 此函数定义使用了卫语句
             */
            Logger::ptr getLogger(const std::string& name);
            /**
             * @brief 获得默认日志器
             * @return 返回默认日志器的共享基类指针
             * @note 
             */
            Logger::ptr rootLogger();

            /**
             * @brief 全局管理器的析构函数
             */
            ~LoggerManager() 
            {
                // 在析构时，显式清空所有日志器
                // 这会触发 AsyncLogger 的析构，进而调用 AsyncLooper::stop()
                std::unique_lock<std::shared_mutex> lock(mutex_);
                loggers_.clear();
                root_logger_.reset();
            }
        private:
            /**
             * @brief 日志管理器类的构造函数执行时添加了默认的日志器
             */
            LoggerManager();
        private:
            std::shared_mutex mutex_; 
            Logger::ptr root_logger_; //默认日志器
            std::unordered_map<std::string, Logger::ptr> loggers_;
    };
}

