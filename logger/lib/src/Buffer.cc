#include "Buffer.h"
#include <cassert>
#include <cstring>

void mikulog::Buffer::push(const char* data, size_t len)
{
    ensureEnoughSize_(len);
    std::copy(data, data + len, &buffer_[writer_idx_]);
    moveWriter_(len);
}


const char* mikulog::Buffer::peek()
{
    return &buffer_[reader_idx_];
}


size_t mikulog::Buffer::readAbleSize()
{
    return (writer_idx_ - reader_idx_);
}

size_t mikulog::Buffer::writeAbleSize()
{
    return (buffer_.size() - writer_idx_);
}

void mikulog::Buffer::reset()
{
    writer_idx_ = 0;
    reader_idx_ = 0;
}

void mikulog::Buffer::swap(Buffer& buffer)
{
    buffer_.swap(buffer.buffer_);
    std::swap(reader_idx_, buffer.reader_idx_);
    std::swap(writer_idx_, buffer.writer_idx_);
}

bool mikulog::Buffer::empty()
{
    return (reader_idx_ == writer_idx_);
}


void mikulog::Buffer::ensureEnoughSize_(size_t len)
{
    if (len <= writeAbleSize()) return;
    
    // 如果总空间都不够，直接扩容
    if (len > writeAbleSize() + reader_idx_) 
    {
        size_t new_size = 0;
        size_t min_required_size = writer_idx_ + len;
        if(buffer_.size() < THRESHOLD_BUFFER_SIZE)
        {
            new_size = std::max(buffer_.size() * 2, min_required_size); //小于标准值就翻倍增长
        }
        else
        {
            new_size = std::max(buffer_.size() + INCREMENT_BUFFER_SIZE, min_required_size);
        }
        buffer_.resize(new_size);
    }
    // 否则，说明总空间是够的，只是数据需要整理
    else 
    {
        size_t readable = readAbleSize();
        // 使用 memmove 是最安全的，因为它能处理源和目标重叠的情况
        std::memmove(&buffer_[0], &buffer_[reader_idx_], readable);
        reader_idx_ = 0;
        writer_idx_ = readable;
    }
    assert(len <= writeAbleSize());
}


void mikulog::Buffer::moveReader(size_t len)
{
    assert(len <= readAbleSize());
    reader_idx_ += len;
}

void mikulog::Buffer::moveWriter_(size_t len)
{
    assert(len + writer_idx_ <= buffer_.size());
    writer_idx_ += len;
}