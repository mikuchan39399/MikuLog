#pragma once
#include "LogLevel.h"
#include "Util.h"
#include <thread>
#include <string>
#include <iostream>

/**
 * 包含: 一条日志信息所需的各种要素
 * 日志的输出时间
 * 日志等级
 * 源文件名称
 * 源代码编辑器行号
 * 线程ID
 * 日志主体消息
 * 日志器名称
 */


namespace mikulog
{
    /**
     * @brief 管理一条日志信息所需各种要素的类
     */
    class LogMsg
    {
        public:
            /**
             * @brief LogMsg类的构造函数
             * @param level 日志等级
             * @param line 行号
             * @param file 源文件名
             * @param logger 日志器名称
             * @param msg 有效信息数据
             * @note 这里标识的参数代表都要显式传入
             */
            LogMsg
            (
                LogLevel::value level, 
                size_t line, 
                const std::string& file, 
                const std::string& logger, 
                const std::string& msg
            );

            /**
             * @brief 获取日志时间戳
             * @return time_t
             */
            time_t getTime() const;

            /**
             * @brief 获取日志等级
             * @return LogLevel::value
             */
            LogLevel::value getLevel() const;

            /**
             * @brief 获取行号
             * @return size_t
             */
            size_t getLine() const;
            /**
             * @brief 获取线程ID
             * @return std::thread::id
             */
            std::thread::id getTid() const;

            /**
             * @brief 获取源文件名
             * @return const std::string&
             */
            const std::string& getFile() const;

            /**
             * @brief 获取日志器名称
             * @return const std::string&
             */
            const std::string& getLogger() const;

            /**
             * @brief 获取有效消息数据
             * @return const std::string&
             */
            const std::string& getPayload() const;
        private:
            time_t ctime_;              //日志时间戳
            LogLevel::value level_;     //日志等级
            size_t line_;               //行号
            std::thread::id tid_;       //线程ID
            std::string file_;          //源文件名
            std::string logger_;        //日志器名称
            std::string payload_;       //有效消息数据
    };
}