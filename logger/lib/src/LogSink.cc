#include "LogSink.h"
#include <cassert>
#include <sstream>

void mikulog::StdoutSink::log(const char* data, size_t len)
{
    std::cout.write(data, len);
}

mikulog::FileSink::FileSink(const std::string& pathname)
:
pathname_(pathname)
{
    //创建日志所需所有父级目录
    util::File::createDirectory(util::File::getPath(pathname_));
    //创建并打开日志文件
    ofs_.open(pathname_, std::ios::binary | std::ios::app/*追加模式*/);
    assert(ofs_.is_open());
}


void mikulog::FileSink::log(const char* data, size_t len)
{
    ofs_.write(data, len);
    assert(ofs_.good());
}


mikulog::RollBySizeSink::RollBySizeSink(const std::string& basename, size_t max_size)
:
basename_(basename), 
max_fsize_(max_size), 
cur_fsize_(0)
{
    std::string pathname = createNewFileName_();
    //创建日志所需所有父级目录
    util::File::createDirectory(util::File::getPath(pathname));
    //创建并打开日志文件
    ofs_.open(pathname, std::ios::binary | std::ios::app/*追加模式*/);
    assert(ofs_.is_open());
}


void mikulog::RollBySizeSink::log(const char* data, size_t len)
{
    if(cur_fsize_ > 0 && cur_fsize_ + len > max_fsize_)
    {
        cur_fsize_ = 0;
        ofs_.close(); //记得关掉之前打开的文件流
        std::string pathname = createNewFileName_();
        ofs_.open(pathname, std::ios::binary | std::ios::app);
        assert(ofs_.is_open());
    }
    ofs_.write(data, len);
    assert(ofs_.good());
    cur_fsize_ += len;
}


std::string mikulog::RollBySizeSink::createNewFileName_()
{
    //获取系统时间, 用时间来构造文件名扩展名
    time_t t = util::Date::getTime();
    struct tm lt;
    localtime_r(&t, &lt);
    std::stringstream filename;
    filename << basename_;
    filename << lt.tm_year + 1900;
    filename << lt.tm_mon + 1;
    filename << lt.tm_mday;
    filename << lt.tm_hour;
    filename << lt.tm_min;
    filename << lt.tm_sec;
    filename << "-";
    filename << std::to_string(name_count_++);
    filename << ".log";
    return filename.str();
}


mikulog::RollByTimeSink::RollByTimeSink(const std::string& basename, TimeGap gap_type)
:
basename_(basename), 
gap_type_(gap_type)
{
    time_t now = util::Date::getTime();
    updateNextRollTime(now);

    switch(gap_type_)
    {
        case TimeGap::GAP_SECOND: gap_size_ = 1; break;
        case TimeGap::GAP_MINUTE: gap_size_ = 60; break;
        case TimeGap::GAP_HOUR:   gap_size_ = 3600; break;
        case TimeGap::GAP_DAY:    gap_size_ = 24 * 3600; break;
        default: gap_size_ = 3600; // 默认为小时
    }
    
    // 文件打开逻辑
    std::string pathname = createNewFileName_();
    util::File::createDirectory(util::File::getPath(pathname));
    ofs_.open(pathname, std::ios::binary | std::ios::app);
    assert(ofs_.is_open());
}

void mikulog::RollByTimeSink::log(const char* data, size_t len)
{
    time_t now = util::Date::getTime();
    if (now >= next_rollover_time_)
    {
        ofs_.close();
        std::string pathname = createNewFileName_();
        ofs_.open(pathname, std::ios::binary | std::ios::app);
        assert(ofs_.is_open());

        time_t now = util::Date::getTime();
        updateNextRollTime(now);
    }
    ofs_.write(data, len);
    assert(ofs_.good());
}

std::string mikulog::RollByTimeSink::createNewFileName_()
{
    time_t t = util::Date::getTime();
    struct tm lt;
    localtime_r(&t, &lt);

    std::stringstream filename;
    filename << basename_;

    // 使用 strftime 来根据滚动周期格式化文件名
    char time_buf[128] = {0};
    const char* fmt = "%Y%m%d.log"; // 默认按天
    switch(gap_type_)
    {
        case TimeGap::GAP_SECOND: fmt = "%Y%m%d-%H%M%S.log"; break;
        case TimeGap::GAP_MINUTE: fmt = "%Y%m%d-%H%M.log"; break;
        case TimeGap::GAP_HOUR:   fmt = "%Y%m%d-%H.log"; break;
        case TimeGap::GAP_DAY:    fmt = "%Y%m%d.log"; break;
        default: break;
    }
    strftime(time_buf, sizeof(time_buf), fmt, &lt);
    
    filename << time_buf;
    return filename.str();
}

void mikulog::RollByTimeSink::updateNextRollTime(time_t now)
{
    struct tm lt;
    localtime_r(&now, &lt);

    lt.tm_sec = 0;
    if (gap_type_ >= TimeGap::GAP_HOUR) lt.tm_min = 0;
    if (gap_type_ >= TimeGap::GAP_DAY) lt.tm_hour = 0;
    time_t current = mktime(&lt); //将时间结构体转换为秒数
    next_rollover_time_ = current + gap_size_; 
}