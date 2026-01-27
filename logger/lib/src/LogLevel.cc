#include "LogLevel.h"

const char* mikulog::LogLevel::toString(mikulog::LogLevel::value level)
{
    switch(level)
    {
        case value::DEBUG:
            return "DEBUG";
        case value::INFO:
            return "INFO";
        case value::WARN:
            return "WARN";
        case value::ERROR:
            return "ERROR";
        case value::FATAL:
            return "FATAL";
        case value::OFF:
            return "OFF";
        default:
            return "UNKNOW";
    };
}