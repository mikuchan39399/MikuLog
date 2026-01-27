#pragma once
#include "Util.h"
#include <memory>
#include <fstream>

namespace mikulog
{
    /**
     * @brief 日志落地基类
     */
    class LogSink
    {   
        public:
            using ptr = std::shared_ptr<LogSink>;
            LogSink() = default;
            virtual ~LogSink() = default;

            /**
             * @brief 基类的落地函数
             * @param data 一条c风格的日志消息成品
             * @param len 日志消息的c风格长度
             * @note 纯虚函数，需要派生类覆写
             */
            virtual void log(const char* data, size_t len) = 0;
    };

    /**
     * @brief LogSink的派生类,用于落地日志到标准输出
     */
    class StdoutSink : public LogSink
    {
        public:
            /**
             * @brief 对输出流写入日志
             * @note StdoutSink派生类对基类纯虚函数log的覆写函数
             */
            void log(const char* data, size_t len) override;
    };
    
    /**
     * @brief LogSink的派生类,用于落地日志到指定文件
     */
    class FileSink : public LogSink
    {
        public:
            /**
             * @brief 构造时传入文件名，打开文件，管理操作句柄
             * @param pathname 完整文件名
             * @note FileSink类的构造函数
             */
            FileSink(const std::string& pathname);
            /**
             * @brief 指定文件并写入日志
             * @note FileSink派生类对基类纯虚函数log的覆写函数
             */
            void log(const char* data, size_t len) override;
        private:
            std::string pathname_; //文件路径
            std::ofstream ofs_; //目标文件流
    };

    /**
     * @brief LogSink的派生类,用于落地日志到指定文件并根据大小滚动文件
     */
    class RollBySizeSink : public LogSink
    {
        public:
            /**
             * @brief 构造时传入文件名，打开文件，管理操作句柄
             * @param basename 基本文件名
             * @param max_size 文件滚动的最大大小
             * @note  RollBySizeSink类的构造函数
             */
            RollBySizeSink(const std::string& basename, size_t max_size);
            /**
             * @brief 指定文件写入日志并对文件大小进行滚动
             * @note  RollBySizeSink派生类对基类纯虚函数log的覆写函数
             */
            void log(const char* data, size_t len) override;
        private:
            /**
             * @brief 创建新文件
             * @return 创建的新文件名
             * @note RollBySizeSink类的私有函数
             */
            std::string createNewFileName_();
        private:
            //通过基础文件名加扩展名(时间戳生成)组成实际输出文件路径
            std::string basename_; // ./logs/base-  -> ./logs/base-20020809132332.log
            std::ofstream ofs_; //目标文件流
            size_t max_fsize_; //一个文件的最大字节大小
            size_t cur_fsize_; // 当前文件已经写入的字节数
            size_t name_count_; //创建文件个数
    };
    

    /**
     * @brief LogSink的派生类,用于落地日志到指定文件并根据时间滚动文件
     */
    class RollByTimeSink : public LogSink
    {
        public:
            /**
             * @brief 为时间滚动提供标准的枚举
             */
            enum class TimeGap
            {
                GAP_SECOND, 
                GAP_MINUTE, 
                GAP_HOUR, 
                GAP_DAY, 
                DEFUALT
            };
        public:
            /**
             * @brief 构造时传入文件名，打开文件，管理操作句柄
             * @param basename 基本文件名
             * @param gap_type 传入想要滚动的时间间隔枚举类型
             * @note  
             * RollByTimeSink类的构造函数
             * 重载了左值和右值版本
             */
            RollByTimeSink(const std::string& basename, TimeGap gap_type);
            RollByTimeSink(std::string&& basename, TimeGap gap_type)
            : RollByTimeSink(static_cast<const std::string&>(basename), gap_type) 
            // 直接调用上面的构造函数
            {} 

            /**
             * @brief 指定文件写入日志并对时间间隔进行滚动
             * @note  RollBySizeSink派生类对基类纯虚函数log的覆写函数
             */
            void log(const char* data, size_t len) override;
        private:
            /**
             * @brief 创建新文件
             * @return 创建的新文件名
             * @note RollByTimeSink类的私有函数
             */
            std::string createNewFileName_();

            void updateNextRollTime(time_t now);

        private:
            std::string basename_; // 目标基本文件名
            std::ofstream ofs_; // 目标文件流
            size_t cur_gap_;  //当前的时间间隔个数
            time_t gap_size_; // 滚动周期秒数 (仅对天及以下有效)
            time_t next_rollover_time_; // 下一次滚动的精确时间点
            TimeGap gap_type_; // 保存滚动类型
    };

    /**
     * @brief 通用的日志落地（Sink）对象工厂
     * @note
     * SinkFactory 提供一个静态的、模板化的 'create' 方法，用于创建任意类型的 LogSink 派生类实例。
     * 它利用可变参数模板和完美转发，能够将参数原封不动地传递给具体 Sink 类的构造函数，
     * 从而实现了一个统一、灵活的对象创建接口。
     * 这种设计将对象的创建与使用解耦，使得代码更加整洁和易于维护。
     */
    class SinkFactory
    {
        public:
            /**
             * @brief 创建并返回一个具体的 Sink 实例的共享指针。
             * @tparam SinkType 要创建的具体 Sink 派生类类型 (例如：StdoutSink, FileSink)。
             * @tparam Args Sink 构造函数所需的参数类型包 (由编译器自动推导)。
             * @param args 传递给 SinkType 构造函数的参数列表, 为Args的万能引用。
             * @return 返回创建好的 Sink 对象的基类共享指针 (LogSink::ptr)。
             */
            template <typename SinkType, typename ...Args>
            static LogSink::ptr create(Args&& ...args)
            {
                return std::make_shared<SinkType>(std::forward<Args>(args)...);
            }
    };
}