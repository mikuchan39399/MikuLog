#include "Looper.h"

mikulog::AsyncLooper::AsyncLooper(const Functor& cb, AsyncType type)
:
callback_(cb), 
looper_type_(type), 
stop_(false), 
thread_(std::thread(&AsyncLooper::threadEntry_, this))
{}

void mikulog::AsyncLooper::stop()
{
    stop_ = true;
    cond_con_.notify_all(); //唤醒所有工作线程
    if(looper_type_ == AsyncType::ASYNC_SAFE)cond_pro_.notify_all();
    thread_.join(); //等待工作线程退出
}

void mikulog::AsyncLooper::push(const char* data, size_t len)
{
    //无限扩容不安全
    //固定大小--生产缓冲区中数据满了就阻塞
    std::unique_lock<std::mutex> lock(mutex_);
    if (looper_type_ == AsyncType::ASYNC_SAFE)
    {
        cond_pro_.wait(lock, [&](){ return stop_ || pro_buf_.writeAbleSize() >= len; });
    }
    if (stop_) return;
            
    //到这里说明生产者缓冲区已满足这次push的条件
    pro_buf_.push(data, len); //向生产者缓冲区写入数据
    cond_con_.notify_one(); //就拉一个消费者来处理生产缓冲区中的数据
}


void mikulog::AsyncLooper::threadEntry_()
{
    while(1)
    {
        {
            std::unique_lock<std::mutex> lock(mutex_);
            if (stop_ && pro_buf_.empty()) break;
            cond_con_.wait(lock, [&](){ return stop_ || !pro_buf_.empty(); }); //保证生产者缓冲区有数据可读
            con_buf_.swap(pro_buf_);
            if(looper_type_ == AsyncType::ASYNC_SAFE)
            {
                cond_pro_.notify_all(); //唤醒所有生产者
                //只在安全状态才可能阻塞
            }
        }
        callback_(con_buf_);
        con_buf_.reset();
    }
}