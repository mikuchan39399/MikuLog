#pragma once
#include "Logger.h"

namespace mikulog
{
    Logger::ptr getLogger(const std::string& name)
    {
        return mikulog::LoggerManager::getInstance().getLogger(name);
    }

    Logger::ptr rootLogger(const std::string& name)
    {
        return mikulog::LoggerManager::getInstance().rootLogger();
    }

    #define ROOT_DEBUG(fmt, ...) mikulog::LoggerManager::getInstance().rootLogger()->debug(__FILE__, __LINE__, fmt, ##__VA_ARGS__)
    #define ROOT_INFO(fmt, ...)  mikulog::LoggerManager::getInstance().rootLogger()->info(__FILE__, __LINE__, fmt, ##__VA_ARGS__)
    #define ROOT_WARN(fmt, ...)  mikulog::LoggerManager::getInstance().rootLogger()->warn(__FILE__, __LINE__, fmt, ##__VA_ARGS__)
    #define ROOT_ERROR(fmt, ...) mikulog::LoggerManager::getInstance().rootLogger()->error(__FILE__, __LINE__, fmt, ##__VA_ARGS__)
    #define ROOT_FATAL(fmt, ...) mikulog::LoggerManager::getInstance().rootLogger()->fatal(__FILE__, __LINE__, fmt, ##__VA_ARGS__)

    // --- 使用指定的 logger 对象 ---
    #define DEBUG(logger, fmt, ...) (logger)->debug(__FILE__, __LINE__, fmt, ##__VA_ARGS__)
    #define INFO(logger, fmt, ...)  (logger)->info(__FILE__, __LINE__, fmt, ##__VA_ARGS__)
    #define WARN(logger, fmt, ...)  (logger)->warn(__FILE__, __LINE__, fmt, ##__VA_ARGS__)
    #define ERROR(logger, fmt, ...) (logger)->error(__FILE__, __LINE__, fmt, ##__VA_ARGS__)
    #define FATAL(logger, fmt, ...) (logger)->fatal(__FILE__, __LINE__, fmt, ##__VA_ARGS__)
}