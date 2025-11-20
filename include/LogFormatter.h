#pragma once
#include "LogLevel.h"
#include "LogMessage.h"
#include <memory>
#include <vector>


/**
 * 功能: 对日志消息进行格式化, 组织为指定格式字符串
 */


namespace mikulog
{
    /**
     * @brief 一个管理各种格式化字符串操作的类
     * @note 这是一个基类
     */
    class FormatItem
    {
        public:
            /**
             * @brief 父类的共享指针，用于管理所有子类对象的生命周期
             */
            using ptr = std::shared_ptr<FormatItem>;
            virtual ~FormatItem() = default; // 虚基类应该有虚析构函数
            /**
             * @brief 所有子类都必须覆写的纯虚格式化函数
             * @param out 输出流
             * @param msg 一个LogMsg的引用对象
             * @note const
             */
            virtual void format(std::ostream& out, LogMsg& msg) const = 0;
    };

    /**
     * @brief 格式化消息子类
     * @note FormatItem的子类
     */
    class MsgFormatItem final : public FormatItem
    {
        public:
            /**
             * @brief 负责消息部分格式化
             */
            void format(std::ostream& out, LogMsg& msg) const override;
    };

    /**
     * @brief 格式化日志等级子类
     * @note FormatItem的子类
     */
    class LevelFormatItem final : public FormatItem
    {
        public:
            /**
             * @brief 负责日志等级部分格式化
             */
            void format(std::ostream& out, LogMsg& msg) const override;
    };

    /**
     * @brief 格式化行号子类
     * @note FormatItem的子类
     */
    class LineFormatItem final : public FormatItem
    {
        public:
            /**
             * @brief 负责行号部分初始化
             */
            void format(std::ostream& out, LogMsg& msg) const override;
    };

    /**
     * @brief 格式化线程id子类
     * @note FormatItem的子类
     */
    class ThreadFormatItem final : public FormatItem
    {
        public:
            /**
             * @brief 负责线程id部分初始化
             */
            void format(std::ostream& out, LogMsg& msg) const override;
    };

    /**
     * @brief 格式化时间子类
     * @note FormatItem的子类
     */
    class TimeFormatItem final : public FormatItem
    {
        public:
            /**
             * @brief 为时间格式化提供格式
             * @note TimeFormatItem子类的构造函数 左值和右值版都有
             */
            TimeFormatItem(const std::string& fmt = "%H:%M:%S");
            TimeFormatItem(std::string&& fmt = "%H:%M:%S");
            /**
             * @brief 负责时间部分格式化
             */
            void format(std::ostream& out, LogMsg& msg) const override;
        private:
            std::string time_fmt_; // %H:%M:%S, 这是一个用来格式化的格式
    };

    /**
     * @brief 格式化文件名子类
     * @note FormatItem的子类
     */
    class FileFormatItem final : public FormatItem
    {
        public:
            /**
             * @brief 负责文件名部分格式化
             */
            void format(std::ostream& out, LogMsg& msg) const override;
    };

    /**
     * @brief 格式化日志器名称子类
     * @note FormatItem的子类
     */
    class LoggerFormatItem final : public FormatItem
    {
        public:
            /**
             * @brief 负责日志器名称部分格式化
             */
            void format(std::ostream& out, LogMsg& msg) const override;
    };

    /**
     * @brief 格式化制表符部分子类
     * @note FormatItem的子类
     */
    class TabFormatItem final : public FormatItem
    {
        public:
            /**
             * @brief 负责制表符部分格式化
             */
            void format(std::ostream& out, LogMsg& msg) const override;
    };

    /**
     * @brief 格式化换行符部分子类
     * @note FormatItem的子类
     */
    class NLineFormatItem final : public FormatItem
    {
        public:
            /**
             * @brief 负责换行符部分格式化
             */
            void format(std::ostream& out, LogMsg& msg) const override;
    };

    /**
     * @brief 格式化其他部分子类
     * @note FormatItem的子类
     */
    class OtherFormatItem final : public FormatItem
    {
        public:
            /**
             * @brief 初始化string私有变量
             * @note OtherFormatItem子类的构造函数
             */
            OtherFormatItem(const std::string& str);
            /**
             * @brief 负责其他部分格式化
             */
            void format(std::ostream& out, LogMsg& msg) const override;
        private:
            std::string str_;
    };

    /**
     * @brief 格式化操作的集合类
     * @note %d 表示日期, 包含子格式 {%H:%M:%S}
     * @note %t 表示线程ID
     * @note %c 表示日志M器名称
     * @note %f 表示源码文件名
     * @note %l 表示源码行号
     * @note %p 表示日志等级
     * @note %T 表示制表符缩进
     * @note %m 表示主体消息
     * @note %n 表示换行
     */
    class Formatter
    {
        public:
            using ptr = std::shared_ptr<Formatter>;
            /**
             * @brief 为格式化提供格式
             * @note Formatter类的构造函数
             */
            // Formatter(const std::string& pattern = "[%d{%H:%M:%S}][%t][%c][%f:%l][%p]%T%m%n");
            Formatter(const std::string& pattern = "[%d{%Y-%m-%d %H:%M:%S}] [%p] [%c] [%f:%l] - %m%n");

            /**
             * @brief 对一条消息进行格式化
             * @param msg LogMsg引用对象, 存储了完整的信息
             * @return 返回格式化后的字符串 string
             */
            std::string format(LogMsg& msg) const;

            /**
             * @brief 对一条消息进行格式化
             * @param out 输出流
             * @param msg 一个LogMsg的引用对象
             * @note 将格式化后的消息放入输出流 out
             */
            void format(std::ostream& out, LogMsg& msg) const;
        private:
            /**
             * @brief 对格式化规则字符串进行解析
             * @return 规则字符串是否合法布尔值
             * @note 私有函数
             */
            bool parsePattern_();

            /**
             * @brief 根据不同格式化字符创建不同的格式化子项对象并塞进items_
             * @note parsePattern_函数使用的辅助函数
             */
            FormatItem::ptr createItem_(const std::string& key, const std::string& val);

        private:
            std::string pattern_; //格式字符串
            std::vector<FormatItem::ptr> items_; //按顺序存放着格式化规则字符串解析出的一些格式化子类
    };
}