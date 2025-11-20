#include "LogMessage.h"

mikulog::LogMsg::LogMsg
(
    LogLevel::value level, 
    size_t line, 
    const std::string& file, 
    const std::string& logger, 
    const std::string& msg
)
:
ctime_(util::Date::getTime()), 
level_(level), 
line_(line), 
tid_(std::this_thread::get_id()), 
file_(file), 
logger_(logger), 
payload_(msg)
{}

time_t mikulog::LogMsg::getTime() const
{
    return ctime_;
}

mikulog::LogLevel::value mikulog::LogMsg::getLevel() const
{
    return level_;
}

size_t mikulog::LogMsg::getLine() const
{
    return line_;
}

std::thread::id mikulog::LogMsg::getTid() const
{
    return tid_;
}

const std::string& mikulog::LogMsg::getFile() const
{
    return file_;
}

const std::string& mikulog::LogMsg::getLogger() const
{
    return logger_;
}

const std::string& mikulog::LogMsg::getPayload() const
{
    return payload_;
}