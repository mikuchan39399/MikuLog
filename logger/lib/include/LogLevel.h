#pragma once


namespace mikulog
{
    /**
     * @brief 一个提供日志等级的类
     */
    class LogLevel
    {
        public:
            /**
             * @brief 一个强类型枚举
             */
            enum class value
            {
                UNKNOW = 0,     //未知
                DEBUG,          //正常
                INFO,           //提示
                WARN,           //警告
                ERROR,          //错误
                FATAL,          //致命错误
                OFF             //关闭
            };

            /**
             * @brief 一个把强类型枚举变量转换为c风格字符串的函数
             * @param 强类型枚举变量
             * @return 转换成的c风格字符串，是个字符串常量
             */
            static const char* toString(LogLevel::value level);
    };
}