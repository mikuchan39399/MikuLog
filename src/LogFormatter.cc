#include "LogFormatter.h"
#include "LogMessage.h"
#include <cassert>
#include <sstream>


void mikulog::MsgFormatItem::format(std::ostream& out, LogMsg& msg) const
{
    out << msg.getPayload();
}

void mikulog::LevelFormatItem::format(std::ostream& out, LogMsg& msg) const
{
    out << LogLevel::toString(msg.getLevel());
}

void mikulog::LineFormatItem::format(std::ostream& out, LogMsg& msg) const
{
    out << msg.getLine();
}

void mikulog::ThreadFormatItem::format(std::ostream& out, LogMsg& msg) const
{
    out << msg.getTid();
}

mikulog::TimeFormatItem::TimeFormatItem(const std::string& fmt)
:
time_fmt_(fmt)
{}

mikulog::TimeFormatItem::TimeFormatItem(std::string&& fmt)
:
time_fmt_(std::move(fmt))
{}

void mikulog::TimeFormatItem::format(std::ostream& out, LogMsg& msg) const
{
    struct tm t;
    time_t sec = msg.getTime();
    localtime_r(&sec, &t);
    char tmp[32] = {0}; //格式化载体
    strftime(tmp, 31, time_fmt_.c_str(), &t); //进行格式化
    out << tmp;
}

void mikulog::FileFormatItem::format(std::ostream& out, LogMsg& msg) const
{
    out << msg.getFile();
}

void mikulog::LoggerFormatItem::format(std::ostream& out, LogMsg& msg) const
{
    out << msg.getLogger();
}

void mikulog::TabFormatItem::format(std::ostream& out, LogMsg& msg) const
{
    out << "\t";
}

void mikulog::NLineFormatItem::format(std::ostream& out, LogMsg& msg) const
{
    out << "\n";
}


mikulog::OtherFormatItem::OtherFormatItem(const std::string& str)
:
str_(str)
{}

void mikulog::OtherFormatItem::format(std::ostream& out, LogMsg& msg) const
{
    out << str_;
}


mikulog::Formatter::Formatter(const std::string& pattern)
:
pattern_(pattern)
{
    assert(parsePattern_());
}

void mikulog::Formatter::format(std::ostream& out, LogMsg& msg) const
{
    for(auto& item : items_)
    {
        item->format(out, msg);
    }
}

std::string mikulog::Formatter::format(LogMsg& msg) const
{
    std::stringstream ss;
    format(ss, msg); //这里调用上一个流版本的format
    return ss.str();
}

bool mikulog::Formatter::parsePattern_()
{
    std::vector<std::pair<std::string, std::string>> fmt_order;
    size_t pos = 0;
    std::string key, val;
    while(pos < pattern_.size())
    {
        if(pattern_[pos] != '%')
        {
            val.push_back(pattern_[pos++]);
            continue;
        }
        //能走到这里说明此字符是百分号
        if(pos + 1 < pattern_.size() && pattern_[pos + 1] == '%')
        {
            //转义字符表示字面上的百分号
            val.push_back('%');
            pos += 2;
            continue;
        }
        //能走到这说明这个百分号一定表示格式化字符
        //%后边是个格式化字符, 代表原始字符串处理完毕
        if(!val.empty())
        {
            fmt_order.push_back(std::make_pair("", val));
            val.clear();
        }

        pos += 1; //pos现在指向格式化字符位置
        if(pos == pattern_.size())
        {
            std::cout << "%后无对应格式化字符!\n";
            return false;
        }
        key = pattern_[pos]; //保存格式化字符为key
        pos += 1; //跳过格式化字符
        //现在pos处于格式化字符后一个位置上,准备检查子规则
        if(pos < pattern_.size() && pattern_[pos] == '{')
        {
            pos += 1; //此时pos指向子规则起始位置
            while(pos < pattern_.size() && pattern_[pos] != '}')
            {
                val.push_back(pattern_[pos++]);
            }
            if(pos == pattern_.size()) //没找到'}';
            {
                std::cout << "子规则{}匹配出错\n";
                return false;
            }
            pos += 1; //跳过'}'
        }
        fmt_order.push_back(std::make_pair(key, val));
        key.clear();
        val.clear();
    }
    if(!val.empty())
    {
        fmt_order.push_back(std::make_pair("", val));
        val.clear();
    }
    for(auto& it : fmt_order)
    {
        items_.push_back(createItem_(it.first, it.second));
    }
    return true;
}


mikulog::FormatItem::ptr mikulog::Formatter::createItem_(const std::string& key, const std::string& val)
{
    if(key == "d") return std::make_shared<TimeFormatItem>(val);
    if(key == "t") return std::make_shared<ThreadFormatItem>();
    if(key == "c") return std::make_shared<LoggerFormatItem>();
    if(key == "f") return std::make_shared<FileFormatItem>();
    if(key == "l") return std::make_shared<LineFormatItem>();
    if(key == "p") return std::make_shared<LevelFormatItem>();
    if(key == "T") return std::make_shared<TabFormatItem>();
    if(key == "m") return std::make_shared<MsgFormatItem>();
    if(key == "n") return std::make_shared<NLineFormatItem>();
    if(key == "") return std::make_shared<OtherFormatItem>(val);
    std::cout << "无对应格式化字符: %" << key << '\n';
    abort();
    return FormatItem::ptr();
}